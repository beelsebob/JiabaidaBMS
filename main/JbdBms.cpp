#include "JBDBMS.hpp"

#include <esp_err.h>
#include <esp_log.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <algorithm>
#include <chrono>
#include <cstring>
#include <numeric>

namespace jbdbms {
    static constexpr size_t kBufferSize = 64;

    static constexpr uint8_t kBeginByte = 0xdd;
    static constexpr uint8_t kEndByte = 0x77;
    static constexpr uint8_t kReadByte = 0xa5;
    static constexpr uint8_t kWriteByte = 0x5a;

    JbdBms::JbdBms() {
        static constexpr size_t uart_buffer_size = (1024 * 2);

        ESP_ERROR_CHECK(uart_driver_install(_uartNum, uart_buffer_size, uart_buffer_size, 10, &_uartQueue, 0));

        uart_config_t uart_config = {
            .baud_rate = 9600,
            .data_bits = UART_DATA_8_BITS,
            .parity = UART_PARITY_DISABLE,
            .stop_bits = UART_STOP_BITS_1,
            .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
            .rx_flow_ctrl_thresh = 0,
            .source_clk = UART_SCLK_DEFAULT,
            .flags =
                {
                    .allow_pd = false,
                    .backup_before_sleep = false,
                },
        };
        ESP_ERROR_CHECK(uart_param_config(_uartNum, &uart_config));

        ESP_ERROR_CHECK(uart_set_pin(_uartNum, 2, 1, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    }u

    JbdBms::~JbdBms() {
        ESP_ERROR_CHECK(uart_driver_delete(_uartNum));
    }

    std::optional<std::vector<uint8_t>> JbdBms::readRegisterRaw(Register registerAddress, Secondf timeout) {
        _request(Mode::Read, static_cast<uint8_t>(registerAddress));

        const std::optional<std::vector<uint8_t>> resp = _readResponse(timeout);
        if (!resp.has_value()) {
            ESP_LOGE(loggingTag, "Failed to read response for register: %s", to_string(registerAddress).c_str());
            return std::nullopt;
        }

        const std::optional<std::vector<uint8_t>> payload = _responsePayload(*resp);
        if (!payload.has_value()) {
            ESP_LOGE(loggingTag, "Failed to find payload for register: %s", to_string(registerAddress).c_str());
            return std::nullopt;
        }

        return payload;
    }

    bool JbdBms::clearPassword(Secondf timeout) {
        return writeRegister<Register::CommandClearPassword>(true, timeout);
    }

    bool JbdBms::enterFactoryMode(Secondf timeout) {
        return writeRegister<Register::CommandEnterFactoryMode>(true, timeout);
    }

    bool JbdBms::exitFactoryMode(bool writeEeprom, Secondf timeout) {
        return writeRegister<Register::CommandExitFactoryMode>(writeEeprom, timeout);
    }

    bool JbdBms::writeRegisterRaw(Register registerAddress, const std::vector<uint8_t>& payload, Secondf timeout) {
        _request(Mode::Write, static_cast<uint8_t>(registerAddress), payload);
        std::optional<std::vector<uint8_t>> resp = _readResponse(timeout);

        if (!resp.has_value()) {
            ESP_LOGE(loggingTag, "No response when writing register: %s", to_string(registerAddress).c_str());
            return false;
        }

        const std::optional<std::vector<uint8_t>> responsePayload = _responsePayload(*resp);
        if (!responsePayload.has_value()) {
            ESP_LOGE(loggingTag, "Failed to write register %s", to_string(registerAddress).c_str());
            return false;
        }

        return true;
    }

    void JbdBms::_request(Mode mode, uint8_t regAddress, std::vector<uint8_t> payload) {
        const size_t payloadSize = payload.size();
        const size_t messageSize = 7 + payloadSize;  // Start byte, mode byte, reg address, payload length, payload, checksum (2 bytes), end byte
        std::vector<uint8_t> message;
        message.reserve(messageSize);

        message.push_back(kBeginByte);
        message.push_back((mode == Mode::Read) ? kReadByte : kWriteByte);
        message.push_back(regAddress);
        message.push_back(static_cast<uint8_t>(payloadSize));

        const size_t headerSize = message.size();
        message.resize(payloadSize + headerSize);
        std::memcpy(message.data() + headerSize, payload.data(), payloadSize);

        const uint16_t checksum = _computeJbdSendChecksum(message);
        message.push_back((checksum >> 8) & 0xFF);
        message.push_back(checksum & 0xFF);
        message.push_back(kEndByte);

        uart_write_bytes(_uartNum, message.data(), message.size());
    }

    std::optional<std::vector<uint8_t>> JbdBms::_readResponse(Secondf timeout) {
        const std::chrono::time_point begin = std::chrono::utc_clock::now();
        const std::chrono::time_point timeoutTime = begin + std::chrono::seconds(static_cast<int>(*timeout * 1000));
        std::vector<uint8_t> response;
        response.reserve(kBufferSize);
        bool foundBeginByte = false;
        size_t expectedLength = std::numeric_limits<size_t>::max();
        while (true) {
            const std::chrono::time_point now = std::chrono::utc_clock::now();
            const std::chrono::milliseconds remainingMillis = std::chrono::duration_cast<std::chrono::milliseconds>(timeoutTime - now);
            if (remainingMillis <= std::chrono::milliseconds(0)) {
                ESP_ERROR_CHECK(uart_flush(_uartNum));
                return std::nullopt;
            }

            size_t available = 0;
            uint8_t buf[kBufferSize];
            ESP_ERROR_CHECK(uart_get_buffered_data_len(_uartNum, &available));
            if (available == 0) {
                vTaskDelay(10 / portTICK_PERIOD_MS);
                continue;
            }

            const size_t toRead = std::min(available, kBufferSize);
            const size_t read = uart_read_bytes(_uartNum, buf, toRead, remainingMillis.count() / portTICK_PERIOD_MS);
            for (size_t i = 0; i < read; ++i) {
                if (!foundBeginByte && buf[i] == kBeginByte) {
                    foundBeginByte = true;
                }

                if (foundBeginByte) {
                    if (response.size() == 3) {
                        expectedLength = 7 + buf[i];
                    }
                    response.push_back(buf[i]);
                    if (response.size() == expectedLength) {
                        ESP_ERROR_CHECK(uart_flush(_uartNum));
                        return response;
                    }
                }
            }
        }

        ESP_ERROR_CHECK(uart_flush(_uartNum));

        return std::nullopt;
    }

    bool JbdBms::_validateMessage(const std::vector<uint8_t>& message) {
        if (message[2] != 0) {
            return false;
        }

        const uint8_t dataLength = message[3];
        if (dataLength + 7 > message.size()) {
            ESP_LOGE(loggingTag, "Message %s reported length %u in %u bytes", to_hex(message).c_str(), dataLength, message.size());
            return false;
        }

        const uint16_t computedChecksum = _computeJbdRecieveChecksum(std::vector(message.begin() + 4, message.begin() + 4 + dataLength));
        const uint16_t recievedChecksum = (message[dataLength + 4] << 8) + message[dataLength + 5];

        if (computedChecksum != recievedChecksum) {
            return false;
        }

        return true;
    }

    std::optional<std::vector<uint8_t>> JbdBms::_responsePayload(const std::vector<uint8_t>& message) {
        bool isValid = _validateMessage(message);
        if (!isValid) {
            return std::nullopt;
        }

        const uint8_t dataLength = message[3];
        return std::vector<uint8_t>(message.begin() + 4, message.begin() + 4 + dataLength);
    }

    uint16_t JbdBms::_computeJbdRecieveChecksum(const std::vector<uint8_t>& payload) {
        const uint16_t sum = std::accumulate(payload.begin(), payload.end(), 0u);
        const uint16_t checkSum = ~(sum + payload.size() - 1);
        return checkSum;
    }

    uint16_t JbdBms::_computeJbdSendChecksum(const std::vector<uint8_t>& message) {
        const uint16_t sum = std::accumulate(message.begin() + 2, message.end(), 0u);
        const uint16_t checkSum = ~(sum - 1);
        return checkSum;
    }
}  // namespace jbdbms
