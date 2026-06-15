#pragma once

#include "Register.hpp"
#include "Types.hpp"

#include <driver/uart.h>
#include <esp_log.h>

namespace jbdbms {
    static constexpr uint32_t kBmsPowerOffErrors = 0x46CA;

    class JbdBms {
    public:
        JbdBms();
        ~JbdBms();

        std::optional<std::vector<uint8_t>> readRegisterRaw(Register registerAddress, Quantity<float, Second> timeout = Secondf(5.0f));

        template <Register R>
            requires((static_cast<uint8_t>(RegisterInfo<R>::availableModes) & kModeReadBit) != 0)
        std::optional<typename RegisterInfo<R>::type> readRegister(Quantity<float, Second> timeout = Secondf(5.0f));

        bool clearPassword(Secondf timeout = Secondf(5.0f));
        bool enterFactoryMode(Secondf timeout = Secondf(5.0f));
        bool exitFactoryMode(bool writeEeprom = false, Secondf timeout = Secondf(5.0f));

        bool writeRegisterRaw(Register registerAddress, const std::vector<uint8_t>& payload, Quantity<float, Second> timeout = Secondf(5.0f));

        template <Register R>
            requires((static_cast<uint8_t>(RegisterInfo<R>::availableModes) & kModeWriteBit) != 0)
        bool writeRegister(const typename RegisterInfo<R>::type value, Secondf timeout = Secondf(5.0f));

    private:
        QueueHandle_t _uartQueue;
        uart_port_t _uartNum = UART_NUM_1;

        void _request(Mode mode, uint8_t regAddress, std::vector<uint8_t> payload = {});

        std::optional<std::vector<uint8_t>> _readResponse(Quantity<float, Second> timeout);

        bool _validateMessage(const std::vector<uint8_t>& message);
        std::optional<std::vector<uint8_t>> _responsePayload(const std::vector<uint8_t>& message);
        uint16_t _computeJbdRecieveChecksum(const std::vector<uint8_t>& payload);
        uint16_t _computeJbdSendChecksum(const std::vector<uint8_t>& message);

        const char* loggingTag = "jbdbms::JbdBms";
    };

    // Template method definitions

    template <Register R>
        requires((static_cast<uint8_t>(RegisterInfo<R>::availableModes) & kModeReadBit) != 0)
    std::optional<typename RegisterInfo<R>::type> JbdBms::readRegister(Quantity<float, Second> timeout) {
        const std::optional<std::vector<uint8_t>> payload = readRegisterRaw(R, timeout);
        if (!payload.has_value()) {
            ESP_LOGE(loggingTag, "Failed to extract payload for register: %s", to_string(R).c_str());
            return std::nullopt;
        }

        std::optional<typename RegisterInfo<R>::type> decoded = RegisterInfo<R>::codec.second(payload.value());
        if (!decoded.has_value()) {
            ESP_LOGE(loggingTag, "Failed to decode value for register: %s", to_string(R).c_str());
            return std::nullopt;
        }

        return decoded;
    }

    template <Register R>
        requires((static_cast<uint8_t>(RegisterInfo<R>::availableModes) & kModeWriteBit) != 0)
    bool JbdBms::writeRegister(const typename RegisterInfo<R>::type value, Secondf timeout) {
        std::vector<uint8_t> encoded = RegisterInfo<R>::codec.first(value);
        return writeRegisterRaw(R, encoded, timeout);
    }

}  // namespace jbdbms
