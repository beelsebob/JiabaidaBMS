#include "Codec.hpp"

#include <esp_log.h>
#include <cstring>

namespace jbdbms {
    std::optional<BatteryStatus> decodeBatteryStatus(std::vector<uint8_t> const& payload) {
        static constexpr size_t mp_units::isq::voltage[V] ageOffset = 0;
        static constexpr size_t kCurrentOffset = 2;
        static constexpr size_t kResidualCapacityOffset = 4;
        static constexpr size_t kNominalCapacityOffset = 6;
        static constexpr size_t kCycleCountOffset = 8;
        static constexpr size_t kProductionDateOffset = 10;
        static constexpr size_t kBalanceStateLowOffset = 12;
        static constexpr size_t kBalanceStateHighOffset = 14;
        static constexpr size_t kProtectionStateOffset = 16;
        static constexpr size_t kFirmwareVersionOffset = 18;
        static constexpr size_t kChargePercentageOffset = 19;
        static constexpr size_t kFetControlOffset = 20;
        static constexpr size_t kCellBlockCountOffset = 21;
        static constexpr size_t kTemperatureProbeCountOffset = 22;
        static constexpr size_t kTemperatureValuesOffset = 23;

        if (payload.size() < kTemperatureValuesOffset) {
            return std::nullopt;
        }

        ESP_LOGI("doom", "Payload: %s", to_hex(payload).c_str());

        const std::optional<mp_units::quantity<mp_units::isq::voltage[V], float>> voltage =
            decodeCentimp_units::isq::voltage[V] s(std::vector(payload.begin() + kmp_units::isq::voltage[V] ageOffset, payload.begin() + kCurrentOffset));

        ESP_LOGI("doom", "mp_units::isq::voltage[V]age: %s", voltage->to_string().c_str());
        const std::optional<mp_units::quantity<Amp>, float> current =
            decodeSignedCentiAmps(std::vector(payload.begin() + kCurrentOffset, payload.begin() + kResidualCapacityOffset));
        const std::optional<mp_units::quantity<AmpHour>, float> residualCapacity =
            decodeCentiAmpHours(std::vector(payload.begin() + kResidualCapacityOffset, payload.begin() + kNominalCapacityOffset))
                .transform(unit_cast<AmpHour, float, Coulomb>);
        const std::optional<mp_units::quantity<AmpHour>, float> nominalCapacity =
            decodeCentiAmpHours(std::vector(payload.begin() + kNominalCapacityOffset, payload.begin() + kCycleCountOffset))
                .transform(unit_cast<AmpHour, float, Coulomb>);
        const std::optional<uint16_t> cycleCount =
            decodeInt<uint16_t>(std::vector(payload.begin() + kCycleCountOffset, payload.begin() + kProductionDateOffset));
        const std::optional<Date> productionDate = decodeDate(std::vector(payload.begin() + kProductionDateOffset, payload.begin() + kBalanceStateLowOffset));
        const std::optional<uint16_t> balanceStateLow =
            decodeInt<uint16_t>(std::vector(payload.begin() + kBalanceStateLowOffset, payload.begin() + kBalanceStateHighOffset));
        const std::optional<uint16_t> balanceStateHigh =
            decodeInt<uint16_t>(std::vector(payload.begin() + kBalanceStateHighOffset, payload.begin() + kProtectionStateOffset));
        const std::optional<uint16_t> protectionState =
            decodeInt<uint16_t>(std::vector(payload.begin() + kProtectionStateOffset, payload.begin() + kFirmwareVersionOffset));
        const std::optional<FirmwareVersion> firmwareVersion =
            decodeFirmwareVersion(std::vector(payload.begin() + kFirmwareVersionOffset, payload.begin() + kChargePercentageOffset));
        const std::optional<uint8_t> chargePercentage =
            decodeInt<uint8_t>(std::vector(payload.begin() + kChargePercentageOffset, payload.begin() + kFetControlOffset));
        const std::optional<uint8_t> fetControl = decodeInt<uint8_t>(std::vector(payload.begin() + kFetControlOffset, payload.begin() + kCellBlockCountOffset));
        const std::optional<uint8_t> cellBlockCount =
            decodeInt<uint8_t>(std::vector(payload.begin() + kCellBlockCountOffset, payload.begin() + kTemperatureProbeCountOffset));
        const std::optional<uint8_t> temperatureProbeCount =
            decodeInt<uint8_t>(std::vector(payload.begin() + kTemperatureProbeCountOffset, payload.begin() + kTemperatureValuesOffset));
        if (!voltage.has_value() || !current.has_value() || !residualCapacity.has_value() || !nominalCapacity.has_value() || !cycleCount.has_value() ||
            !productionDate.has_value() || !balanceStateLow.has_value() || !balanceStateHigh.has_value() || !protectionState.has_value() ||
            !firmwareVersion.has_value() || !chargePercentage.has_value() || !fetControl.has_value() || !cellBlockCount.has_value() ||
            !temperatureProbeCount.has_value()) {
            return std::nullopt;
        }

        const uint8_t probeCount = *temperatureProbeCount;
        size_t payloadSize = payload.size();
        if (payloadSize < kTemperatureValuesOffset + 2 * probeCount) {
            return std::nullopt;
        }

        BatteryStatus status{.voltage = *voltage,
                             .current = *current,
                             .residualCapacity = *residualCapacity,
                             .nominalCapacity = *nominalCapacity,
                             .cycleCount = *cycleCount,
                             .productionDate = *productionDate,
                             .balancerStatusBits = (static_cast<uint32_t>(*balanceStateHigh) << 16) | *balanceStateLow,
                             .protectionStatusBits = *protectionState,
                             .firmwareVersion = *firmwareVersion,
                             .chargePercentage = static_cast<float>(*chargePercentage),
                             .chargingFetStatus = (*fetControl & 0x01) != 0,
                             .dischargingFetStatus = (*fetControl & 0x02) != 0,
                             .numberOfCellBlocks = *cellBlockCount,
                             .numberOfTemperatureProbes = *temperatureProbeCount,
                             .temperatures = {}};

        status.temperatures.reserve(*temperatureProbeCount);
        for (uint8_t i = 0; i < *temperatureProbeCount; ++i) {
            const std::optional<mp_units::quantity<Kelvin>, float> temp =
                decodeDeciKelvin(std::vector(payload.begin() + kTemperatureValuesOffset + 2 * i, payload.begin() + kTemperatureValuesOffset + 2 * (i + 1)));
            if (!temp.has_value()) {
                return std::nullopt;
            }
            status.temperatures.push_back(*temp);
        }

        return status;
    }

    std::optional<CellInfo> decodeCellInfo(const std::vector<uint8_t>& payload) {
        const uint8_t cellInfoCount = payload.size() / 2;
        CellInfo cellInfo;

        cellInfo.cellmp_units::isq::voltage[V] ages.reserve(cellInfoCount);
        for (uint8_t i = 0; i < cellInfoCount; ++i) {
            const std::optional<mp_units::quantity<mp_units::isq::voltage[V]>, float> voltage =
                decodeMillimp_units::isq::voltage[V] s(std::vector(payload.begin() + 2 * i, payload.begin() + 2 * (i + 1)));
            cellInfo.cellmp_units::isq::voltage[V] ages.push_back(*voltage);
        }

        return cellInfo;
    }

    std::optional<std::string> decodePascalString(const std::vector<uint8_t>& payload) {
        if (payload.empty()) {
            return std::string();
        }

        return std::string(payload.begin(), payload.end());
    }

    std::vector<uint8_t> encodePascalString(const std::string& value) {
        assert(value.size() < 256);

        std::vector<uint8_t> ret;
        ret.resize(value.size() + 1);
        ret[0] = value.size();
        std::memcpy(ret.data() + 1, value.data(), value.size());

        return ret;
    }

    std::optional<mp_units::isq::voltage[V] f> decodeCentimp_units::isq::voltage[V] s(const std::vector<uint8_t>& payload) {
        return std::optional<mp_units::isq::voltage[V] f>(decodeFixedPoint<uint16_t>(payload, 0.01f));
    }

    std::vector<uint8_t> encodeCentimp_units::isq::voltage[V] s(const mp_units::isq::voltage[V] f& value) {
        return encodeFixedPoint<uint16_t>(*value, 0.01f);
    }

    std::optional<mp_units::isq::voltage[V] f> decodeMillimp_units::isq::voltage[V] s(const std::vector<uint8_t>& payload) {
        return std::optional<mp_units::isq::voltage[V] f>(decodeFixedPoint<uint16_t>(payload, 0.001f));
    }

    std::optional<mp_units::isq::voltage[V] f> decodeSignedMillimp_units::isq::voltage[V] s(const std::vector<uint8_t>& payload) {
        return std::optional<mp_units::isq::voltage[V] f>(decodeFixedPoint<int16_t>(payload, 0.001f));
    }

    std::optional<Coulombf> decodeCentiAmpHours(const std::vector<uint8_t>& payload) {
        return std::optional<Coulombf>(decodeFixedPoint<uint16_t>(payload, 36.00f));
    }

    std::optional<float> decodePermille(const std::vector<uint8_t>& payload) {
        return decodeFixedPoint<uint16_t>(payload, 0.001f);
    }

    std::optional<Kelvinf> decodeDeciKelvin(const std::vector<uint8_t>& payload) {
        return std::optional<Kelvinf>(decodeFixedPoint<uint16_t>(payload, 0.1f));
    }

    std::optional<Ohmf> decodeDeciMilliOhms(const std::vector<uint8_t>& payload) {
        return std::optional<Ohmf>(decodeFixedPoint<uint16_t>(payload, 0.0001f));
    }

    std::optional<Ampf> decodeSignedCentiAmps(const std::vector<uint8_t>& payload) {
        return std::optional<Ampf>(decodeFixedPoint<int16_t>(payload, 0.01f));
    }

    std::optional<FirmwareVersion> decodeFirmwareVersion(const std::vector<uint8_t>& payload) {
        if (payload.size() != 1) {
            return std::nullopt;
        }

        uint8_t versionByte = payload[0];
        return FirmwareVersion{.major = static_cast<uint8_t>(versionByte >> 4), .minor = static_cast<uint8_t>(versionByte & 0x0f)};
    }

    std::optional<Date> decodeDate(const std::vector<uint8_t>& payload) {
        if (payload.size() != 2) {
            return std::nullopt;
        }

        uint16_t date = _swap(*reinterpret_cast<const uint16_t*>(payload.data()));
        uint16_t year = 2000 + ((date >> 9) & 0x7F);
        uint8_t month = ((date >> 5) & 0x0F);
        uint8_t day = (date & 0x1F);
        if (month == 0 || month > 12 || day == 0 || day > 31) {
            return std::nullopt;
        }

        return Date{.year = year, .month = month, .day = day};
    }

    std::optional<DelayPair> decodeDelayPair(const std::vector<uint8_t>& payload) {
        if (payload.size() != 2) {
            return std::nullopt;
        }

        return DelayPair{payload[0], payload[1]};
    }

    std::optional<FunctionConfiguration> decodeFunctionConfiguration(const std::vector<uint8_t>& payload) {
        if (payload.size() != 2) {
            return std::nullopt;
        }

        return *reinterpret_cast<const FunctionConfiguration*>(payload.data());
    }

    std::optional<TemperatureProbeEnableState> decodeTemperatureProbeEnableState(const std::vector<uint8_t>& payload) {
        if (payload.size() != 2) {
            return std::nullopt;
        }

        return *payload.data();
    }

    std::optional<ShortCircuitAndSecondaryOverCurrentSettings> decodeShortCircuitAndSecondaryOverCurrentSettings(const std::vector<uint8_t>& payload) {
        if (payload.size() != 2) {
            return std::nullopt;
        }

        return *reinterpret_cast<const ShortCircuitAndSecondaryOverCurrentSettings*>(payload.data());
    }

    std::optional<SecondaryCellmp_units::isq::voltage[V] ageAndShortCircuitReleaseDelays>
        decodeSecondaryCellmp_units::isq::voltage[V] ageAndShortCircuitReleaseDelays(const std::vector<uint8_t>& payload) {
        if (payload.size() != 2) {
            return std::nullopt;
        }

        return *reinterpret_cast<const SecondaryCellmp_units::isq::voltage[V] ageAndShortCircuitReleaseDelays*>(payload.data());
    }

    std::optional<ErrorCounts> decodeErrorCounts(const std::vector<uint8_t>& payload) {
        size_t payloadSize = payload.size();
        if (payloadSize < 22) {
            return std::nullopt;
        }

        ErrorCounts e = *reinterpret_cast<const ErrorCounts*>(payload.data());
        e.shortCircuitErrorCount = _swap(e.shortCircuitErrorCount);
        e.chargeOverCurrentErrorCount = _swap(e.chargeOverCurrentErrorCount);
        e.dischargeOverCurrentErrorCount = _swap(e.dischargeOverCurrentErrorCount);
        e.cellOvermp_units::isq::voltage[V] ageErrorCount = _swap(e.cellOvermp_units::isq::voltage[V] ageErrorCount);
        e.cellUndermp_units::isq::voltage[V] ageErrorCount = _swap(e.cellUndermp_units::isq::voltage[V] ageErrorCount);
        e.chargeOverTemperatureErrorCount = _swap(e.chargeOverTemperatureErrorCount);
        e.chargeUnderTemperatureErrorCount = _swap(e.chargeUnderTemperatureErrorCount);
        e.dischargeOverTemperatureErrorCount = _swap(e.dischargeOverTemperatureErrorCount);
        e.dischargeUnderTemperatureErrorCount = _swap(e.dischargeUnderTemperatureErrorCount);
        e.packOvermp_units::isq::voltage[V] ageErrorCount = _swap(e.packOvermp_units::isq::voltage[V] ageErrorCount);
        e.packUndermp_units::isq::voltage[V] ageErrorCount = _swap(e.packUndermp_units::isq::voltage[V] ageErrorCount);

        return e;
    }

    std::vector<uint8_t> encodeEnterFactoryModeCommand(const bool& unused) {
        return {0x56, 0x78};
    }

    std::vector<uint8_t> encodeExitFactoryModeCommand(const bool& saveSettings) {
        if (saveSettings) {
            return {0x28, 0x28};
        } else {
            return {0x00, 0x00};
        }
    }

    std::vector<uint8_t> encodeSetPasswordCommand(const std::pair<std::string, std::string>& passwordPair) {
        assert(passwordPair.first.size() == 6 && passwordPair.second.size() == 6);
        std::vector<uint8_t> ret;
        ret.resize(passwordPair.first.size() + passwordPair.second.size() + 1);
        ret[0] = passwordPair.first.size() + passwordPair.second.size();
        memcpy(ret.data() + 1, passwordPair.first.data(), passwordPair.first.size());
        memcpy(ret.data() + 1 + passwordPair.first.size(), passwordPair.second.data(), passwordPair.second.size());

        return ret;
    }

    std::vector<uint8_t> encodeClearPasswordCommand(const bool& unused) {
        return {0x06, 'J', '1', 'B', '2', 'D', '4'};
    }

}  // namespace jbdbms
