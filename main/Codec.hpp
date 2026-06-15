#pragma once

#include "Types.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

namespace jbdbms {
    template <typename T>
    using DecoderFunction = std::optional<T> (*)(const std::vector<uint8_t>& payload);
    template <typename T>
    using EncoderFunction = std::vector<uint8_t> (*)(const T& value);

    template <typename T>
    using Codec = std::pair<EncoderFunction<T>, DecoderFunction<T>>;

    template <typename T>
    std::optional<T> decodeInt(const std::vector<uint8_t>& payload) {
        if (payload.size() != sizeof(T)) {
            return std::nullopt;
        }

        const T rawValue = _swap(*reinterpret_cast<const T*>(payload.data()));
        return rawValue;
    }

    inline std::string to_hex(const std::vector<uint8_t>& data) {
        std::string result;
        result += "< ";
        for (const uint8_t byte : data) {
            char buf[3];
            std::snprintf(buf, sizeof(buf), "%02X", byte);
            result += buf;
            result += " ";
        }
        result += ">";
        return result;
    }

    template <typename T>
    std::vector<uint8_t> encodeInt(const T& value) {
        std::vector<uint8_t> payload;
        payload.resize(sizeof(T));
        uint16_t* payloadDataPtr = reinterpret_cast<uint16_t*>(payload.data());
        *payloadDataPtr = _swap(value);
        return payload;
    }

    template <typename T>
    static constexpr Codec<T> intCodec{encodeInt<T>, decodeInt<T>};

    template <typename T>
    std::optional<float> decodeFixedPoint(const std::vector<uint8_t>& payload, float scaleFactor, float offset = 0.0f) {
        const std::optional<T> rawValueOpt = decodeInt<T>(payload);
        if (!rawValueOpt.has_value()) {
            return std::nullopt;
        }
        return static_cast<float>(*rawValueOpt) * scaleFactor + offset;
    }

    template <typename T>
    std::vector<uint8_t> encodeFixedPoint(const float& value, float scaleFactor, float offset = 0.0f) {
        const T rawValue((value - offset) / scaleFactor);
        return encodeInt<T>(rawValue);
    }

    template <typename T>
    std::optional<T> invalidDecoder(const std::vector<uint8_t>& payload);
    template <typename T>
    std::vector<uint8_t> invalidEncoder(const T& value);

    std::optional<Voltf> decodeCentiVolts(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeCentiVolts(const Voltf& value);
    static constexpr Codec<Voltf> centiVoltsCodec{encodeCentiVolts, decodeCentiVolts};

    std::optional<Voltf> decodeMilliVolts(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeMilliVolts(const Voltf& value);
    static constexpr Codec<Voltf> milliVoltsCodec{encodeMilliVolts, decodeMilliVolts};

    std::optional<Voltf> decodeSignedMilliVolts(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeSignedMilliVolts(const Voltf& value);
    static constexpr Codec<Voltf> signedMilliVoltsCodec{encodeSignedMilliVolts, decodeSignedMilliVolts};

    std::optional<Coulombf> decodeCentiAmpHours(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeCentiAmpHours(const Coulombf& value);
    static constexpr Codec<Coulombf> centiAmpHoursCodec{encodeCentiAmpHours, decodeCentiAmpHours};

    std::optional<Ampf> decodeSignedCentiAmps(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeSignedCentiAmps(const Ampf& value);
    static constexpr Codec<Ampf> signedCentiAmpsCodec{encodeSignedCentiAmps, decodeSignedCentiAmps};

    std::optional<Ohmf> decodeDeciMilliOhms(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeDeciMilliOhms(const Ohmf& value);
    static constexpr Codec<Ohmf> deciMilliOhmCodec{encodeDeciMilliOhms, decodeDeciMilliOhms};

    std::optional<float> decodePermille(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodePermille(const float& value);
    static constexpr Codec<float> permilleCodec{encodePermille, decodePermille};

    std::optional<Kelvinf> decodeDeciKelvin(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeDeciKelvin(const Kelvinf& value);
    static constexpr Codec<Kelvinf> deciKelvinCodec{encodeDeciKelvin, decodeDeciKelvin};

    std::optional<BatteryStatus> decodeBatteryStatus(const std::vector<uint8_t>& payload);
    static constexpr Codec<BatteryStatus> batteryStatusCodec{invalidEncoder<BatteryStatus>, decodeBatteryStatus};
    std::optional<CellInfo> decodeCellInfo(const std::vector<uint8_t>& payload);
    static constexpr Codec<CellInfo> cellInfoCodec{invalidEncoder<CellInfo>, decodeCellInfo};

    std::optional<std::string> decodePascalString(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodePascalString(const std::string& value);
    static constexpr Codec<std::string> pascalStringCodec{encodePascalString, decodePascalString};

    std::optional<FirmwareVersion> decodeFirmwareVersion(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeFirmwareVersion(const FirmwareVersion& version);
    static constexpr Codec<FirmwareVersion> firmwareVersionCodec{encodeFirmwareVersion, decodeFirmwareVersion};

    std::optional<Date> decodeDate(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeDate(const Date& value);
    static constexpr Codec<Date> dateCodec{encodeDate, decodeDate};

    std::optional<DelayPair> decodeDelayPair(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeDelayPair(const DelayPair& value);
    static constexpr Codec<DelayPair> delayPairCodec{encodeDelayPair, decodeDelayPair};

    std::optional<FunctionConfiguration> decodeFunctionConfiguration(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeFunctionConfiguration(const FunctionConfiguration& value);
    static constexpr Codec<FunctionConfiguration> functionConfigurationCodec{encodeFunctionConfiguration, decodeFunctionConfiguration};

    std::optional<TemperatureProbeEnableState> decodeTemperatureProbeEnableState(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeTemperatureProbeEnableState(const TemperatureProbeEnableState& value);
    static constexpr Codec<TemperatureProbeEnableState> temperatureProbeEnableStateCodec{encodeTemperatureProbeEnableState, decodeTemperatureProbeEnableState};

    std::optional<ShortCircuitAndSecondaryOverCurrentSettings> decodeShortCircuitAndSecondaryOverCurrentSettings(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeShortCircuitAndSecondaryOverCurrentSettings(const ShortCircuitAndSecondaryOverCurrentSettings& value);
    static constexpr Codec<ShortCircuitAndSecondaryOverCurrentSettings> shortCircuitAndSecondaryOverCurrentSettingsCodec{
        encodeShortCircuitAndSecondaryOverCurrentSettings, decodeShortCircuitAndSecondaryOverCurrentSettings};

    std::optional<SecondaryCellVoltageAndShortCircuitReleaseDelays> decodeSecondaryCellVoltageAndShortCircuitReleaseDelays(const std::vector<uint8_t>& payload);
    std::vector<uint8_t> encodeSecondaryCellVoltageAndShortCircuitReleaseDelays(const SecondaryCellVoltageAndShortCircuitReleaseDelays& value);
    static constexpr Codec<SecondaryCellVoltageAndShortCircuitReleaseDelays> secondaryCellVoltageAndShortCircuitReleaseDelaysCodec{
        encodeSecondaryCellVoltageAndShortCircuitReleaseDelays, decodeSecondaryCellVoltageAndShortCircuitReleaseDelays};

    std::optional<ErrorCounts> decodeErrorCounts(const std::vector<uint8_t>& payload);
    static constexpr Codec<ErrorCounts> errorCountsCodec{invalidEncoder<ErrorCounts>, decodeErrorCounts};

    std::vector<uint8_t> encodeEnterFactoryModeCommand(const bool& unused);
    static constexpr Codec<bool> enterFactoryModeCodec{encodeEnterFactoryModeCommand, invalidDecoder<bool>};
    std::vector<uint8_t> encodeExitFactoryModeCommand(const bool& saveSettings);
    static constexpr Codec<bool> exitFactoryModeCodec{encodeExitFactoryModeCommand, invalidDecoder<bool>};
    std::vector<uint8_t> encodeSetPasswordCommand(const std::pair<std::string, std::string>& passwordPair);
    static constexpr Codec<std::pair<std::string, std::string>> setPasswordCodec{encodeSetPasswordCommand, invalidDecoder<std::pair<std::string, std::string>>};
    std::vector<uint8_t> encodeClearPasswordCommand(const bool& unused);
    static constexpr Codec<bool> clearPasswordCodec{encodeClearPasswordCommand, invalidDecoder<bool>};

}  // namespace jbdbms
