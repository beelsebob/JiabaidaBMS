#pragma once

#include <mp-units/systems/isq.h>
#include <mp-units/systems/si.h>

#include <bitset>
#include <cstdint>
#include <format>
#include <string>
#include <tuple>
#include <vector>

namespace jbdbms {
    inline const auto amp_hour = mp_units::mag<3600> * mp_units::si::ampere * mp_units::si::second;

    using Coulombf = mp_units::quantity<mp_units::isq::electric_charge[mp_units::si::coulomb]>;
    using Ampf = mp_units::quantity<mp_units::si::ampere, float>;
    using Voltf = mp_units::quantity<mp_units::si::volt, float>;
    using Kelvinf = mp_units::quantity<mp_units::si::kelvin, float>;
    using Secondf = mp_units::quantity<mp_units::si::second, float>;
    using AmpHourf = mp_units::quantity<amp_hour, float>;

    inline uint16_t _swap(uint16_t value) {
        return (value >> 8) | (value << 8);
    }

    inline int16_t _swap(int16_t value) {
        return (value >> 8) | (value << 8);
    }

    inline uint8_t _swap(uint8_t value) {
        return value;
    }

    enum class BmsStatusBit : uint8_t {
        Okay = 0,
        CellOverVoltageProtection = 1,
        CellUnderVoltageProtection = 2,
        PackOverVoltageProtection = 3,
        PackUnderVoltageProtection = 4,
        ChargeOverVoltageProtection = 5,
        ChargeUnderVoltageProtection = 6,
        DischargeOverVoltageProtection = 7,
        DischargeUnderVoltageProtection = 8,
        ChargeOverCurrentProtection = 9,
        DischargeOverCurrentProtection = 10,
        ShortCircuit = 11,
        AnalogFrontEndError = 12,
        SoftLock = 13,
        ChargeOvertime = 14,
        DischargeOvertime = 15
    };

    static constexpr uint8_t kBmsStatusBitCount = static_cast<uint8_t>(BmsStatusBit::DischargeOvertime) + 1;

    inline std::string to_string(BmsStatusBit statusBit) {
        switch (statusBit) {
            case BmsStatusBit::Okay:
                return "Okay";
            case BmsStatusBit::CellOverVoltageProtection:
                return "CellOverVoltageProtection";
            case BmsStatusBit::PackOverVoltageProtection:
                return "PackOverVoltageProtection";
            case BmsStatusBit::PackUnderVoltageProtection:
                return "PackUnderVoltageProtection";
            case BmsStatusBit::ChargeOverVoltageProtection:
                return "ChargeOverVoltageProtection";
            case BmsStatusBit::ChargeUnderVoltageProtection:
                return "ChargeUnderVoltageProtection";
            case BmsStatusBit::DischargeOverVoltageProtection:
                return "DischargeOverVoltageProtection";
            case BmsStatusBit::DischargeUnderVoltageProtection:
                return "DischargeUnderVoltageProtection";
            case BmsStatusBit::ChargeOverCurrentProtection:
                return "ChargeOverCurrentProtection";
            case BmsStatusBit::DischargeOverCurrentProtection:
                return "DischargeOverCurrentProtection";
            case BmsStatusBit::ShortCircuit:
                return "ShortCircuit";
            case BmsStatusBit::AnalogFrontEndError:
                return "AnalogFrontEndError";
            case BmsStatusBit::SoftLock:
                return "SoftLock";
            case BmsStatusBit::ChargeOvertime:
                return "ChargeOvertime";
            case BmsStatusBit::DischargeOvertime:
                return "DischargeOvertime";
            default:
                return "<Unknown Status Bit>";
        }
    }

    enum class Mode : uint8_t {
        Read = 0,
        Write = 1
    };

    static constexpr uint8_t kModeReadBit = 0x1 << static_cast<uint8_t>(Mode::Read);
    static constexpr uint8_t kModeWriteBit = 0x1 << static_cast<uint8_t>(Mode::Write);

    enum class AvailableModes : uint8_t {
        ReadOnly = kModeReadBit,
        ReadWrite = kModeReadBit | kModeWriteBit,
        WriteOnly = kModeWriteBit
    };

    using DelayPair = std::pair<uint8_t, uint8_t>;

    struct Date {
        uint16_t year;
        uint8_t month;
        uint8_t day;

        std::string to_string() const { return std::format("{:04}-{:02}-{:02}", year, month, day); }
    };

    struct FirmwareVersion {
        uint8_t major;
        uint8_t minor;

        std::string to_string() const { return std::format("{}.{}", major, minor); }
    };

    struct BatteryStatus {
        Voltf voltage;
        Ampf current;
        AmpHourf residualCapacity;
        AmpHourf nominalCapacity;
        uint16_t cycleCount;
        Date productionDate;
        std::bitset<32> balancerStatusBits;
        std::bitset<16> protectionStatusBits;
        FirmwareVersion firmwareVersion;
        float chargePercentage;
        bool chargingFetStatus;
        bool dischargingFetStatus;
        uint8_t numberOfCellBlocks;
        uint8_t numberOfTemperatureProbes;
        std::vector<Kelvinf> temperatures;

        std::string to_string() const {
            std::string protectionStatusString = protectionStatusBits.none() ? "Okay" : "";
            for (uint8_t bit = 0; bit < kBmsStatusBitCount; ++bit) {
                if (protectionStatusBits[bit]) {
                    protectionStatusString += jbdbms::to_string(static_cast<BmsStatusBit>(bit));
                    protectionStatusString += " ";
                }
            }
            std::string fetStatusString = std::format("Charging {} - Discharging {}", chargingFetStatus ? "ON" : "OFF", dischargingFetStatus ? "ON" : "OFF");
            std::string temperatureString = "";
            for (Kelvinf temperature : temperatures) {
                temperatureString += std::format("{} ", Quantity<float, Celcius>(temperature).to_string());
            }
            return std::format(
                "\
- Number of Cell Blocks: {}\n\
- Voltage: {}\n\
- Current: {}\n\
- Capacity: {} / {} ({})\n\
- Production Date: {}\n\
- Balancer Status: {}\n\
- Protection Status: {}\n\
- Firmware Version: {}\n\
- FET Status: {}\n\
- Temperature Probes: {}\n",
                numberOfCellBlocks, voltage.to_string(), current.to_string(), residualCapacity.to_string(), nominalCapacity.to_string(), chargePercentage,
                productionDate.to_string(), balancerStatusBits.to_string(), protectionStatusString, firmwareVersion.to_string(), fetStatusString,
                temperatureString);
        }
    };

    struct CellInfo {
        std::vector<Voltf> cellVoltages;

        std::string to_string() const {
            std::string result;
            result += "Cell Voltages:\n";
            for (size_t i = 0; i < cellVoltages.size(); ++i) {
                result += std::format("  Cell {}: {}\n", i + 1, cellVoltages[i].to_string());
            }
            return result;
        }
    };

    struct FunctionConfiguration {
        bool switchEnabled : 1;
        bool scrlEnabled : 1;
        bool balanceEnabled : 1;
        bool chargeBalanceEnabled : 1;
        bool ledsEnabled : 1;
        bool chargeLevelLedsEnabled : 1;

        std::string to_string() const {
            return std::format("Switch {}, Scrl {}, Balancing {}, Balancing (While Charging) {}, LEDs {}, Charge Level LEDs {}", switchEnabled ? "ON" : "OFF",
                               scrlEnabled ? "ON" : "OFF", balanceEnabled ? "ON" : "OFF", chargeBalanceEnabled ? "ON" : "OFF", ledsEnabled ? "ON" : "OFF",
                               chargeLevelLedsEnabled ? "ON" : "OFF");
        }
    };

    using TemperatureProbeEnableState = std::bitset<8>;

    enum class ShortCircuitDelay : uint8_t {
        Microseconds70 = 0,
        Microseconds100 = 1,
        Microseconds200 = 2,
        Microseconds400 = 3
    };

    inline std::string to_string(ShortCircuitDelay delay) {
        switch (delay) {
            case ShortCircuitDelay::Microseconds70:
                return "70µs";
            case ShortCircuitDelay::Microseconds100:
                return "100µs";
            case ShortCircuitDelay::Microseconds200:
                return "200µs";
            case ShortCircuitDelay::Microseconds400:
                return "400µs";
            default:
                return "<Invalid Short Circuit Delay>";
        }
    }

    enum class ShortCircuitShuntVoltage : uint8_t {
        Millivolts22 = 0,
        Millivolts33 = 1,
        Millivolts44 = 2,
        Millivolts56 = 3,
        Millivolts67 = 4,
        Millivolts78 = 5,
        Millivolts89 = 6,
        Millivolts100 = 7,
    };

    inline std::string to_string(ShortCircuitShuntVoltage voltage) {
        switch (voltage) {
            case ShortCircuitShuntVoltage::Millivolts22:
                return "22mV";
            case ShortCircuitShuntVoltage::Millivolts33:
                return "33mV";
            case ShortCircuitShuntVoltage::Millivolts44:
                return "44mV";
            case ShortCircuitShuntVoltage::Millivolts56:
                return "56mV";
            case ShortCircuitShuntVoltage::Millivolts67:
                return "67mV";
            case ShortCircuitShuntVoltage::Millivolts78:
                return "78mV";
            case ShortCircuitShuntVoltage::Millivolts89:
                return "89mV";
            case ShortCircuitShuntVoltage::Millivolts100:
                return "100mV";
            default:
                return "<Invalid Short Circuit Shunt Resistor Voltage>";
        }
    }

    enum class SecondaryDischargeOverCurrentDelay : uint8_t {
        Milliseconds8 = 0,
        Milliseconds20 = 1,
        Milliseconds40 = 2,
        Milliseconds80 = 3,
        Milliseconds160 = 4,
        Milliseconds320 = 5,
        Milliseconds640 = 6,
        Milliseconds1280 = 7,
    };

    inline std::string to_string(SecondaryDischargeOverCurrentDelay delay) {
        switch (delay) {
            case SecondaryDischargeOverCurrentDelay::Milliseconds8:
                return "8ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds20:
                return "20ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds40:
                return "40ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds80:
                return "80ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds160:
                return "160ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds320:
                return "320ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds640:
                return "640ms";
            case SecondaryDischargeOverCurrentDelay::Milliseconds1280:
                return "1280ms";
            default:
                return "<Invalid Secondary Discharge Over Current Delay>";
        }
    }

    enum class SecondaryDischargeOverCurrentShuntVoltage : uint8_t {
        Millivolts8 = 0,
        Millivolts11 = 1,
        Millivolts14 = 2,
        Millivolts17 = 3,
        Millivolts19 = 4,
        Millivolts22 = 5,
        Millivolts25 = 6,
        Millivolts28 = 7,
        Millivolts31 = 8,
        Millivolts33 = 9,
        Millivolts36 = 10,
        Millivolts39 = 11,
        Millivolts42 = 12,
        Millivolts44 = 13,
        Millivolts47 = 14,
        Millivolts50 = 15,
    };

    inline std::string to_string(SecondaryDischargeOverCurrentShuntVoltage voltage) {
        switch (voltage) {
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts8:
                return "8mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts11:
                return "11mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts14:
                return "14mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts17:
                return "17mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts19:
                return "19mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts22:
                return "22mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts25:
                return "25mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts28:
                return "28mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts31:
                return "31mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts33:
                return "33mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts36:
                return "36mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts39:
                return "39mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts42:
                return "42mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts44:
                return "44mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts47:
                return "47mV";
            case SecondaryDischargeOverCurrentShuntVoltage::Millivolts50:
                return "50mV";
            default:
                return "<Invalid Secondary Discharge Over Current Shunt Resistor Voltage>";
        }
    }

    struct ShortCircuitAndSecondaryOverCurrentSettings {
        bool doubleDischargeOverCurrentSettings : 1;
        bool padding1 : 1;
        bool padding2 : 1;
        ShortCircuitDelay shortCircuitDelay : 2;
        ShortCircuitShuntVoltage shortCircuitShuntVoltage : 3;
        SecondaryDischargeOverCurrentDelay secondaryDischargeOverCurrentDelay : 4;
        SecondaryDischargeOverCurrentShuntVoltage secondaryDischargeOverCurrentShuntVoltage : 4;

        std::string to_string() const {
            return std::format(
                "Double Discharge OC Settings: {}, Short Circuit {} at {} over shunt resitor, discharge secondary over current {} at {} over shunt resistor.",
                doubleDischargeOverCurrentSettings ? "YES" : "NO", jbdbms::to_string(shortCircuitDelay), jbdbms::to_string(shortCircuitShuntVoltage),
                jbdbms::to_string(secondaryDischargeOverCurrentDelay), jbdbms::to_string(secondaryDischargeOverCurrentShuntVoltage));
        }
    };

    enum class SecondaryCellOverVoltageReleaseDelay : uint8_t {
        Seconds1,
        Seconds4,
        Seconds8,
        Seconds16
    };

    inline std::string to_string(SecondaryCellOverVoltageReleaseDelay delay) {
        switch (delay) {
            case SecondaryCellOverVoltageReleaseDelay::Seconds1:
                return "1s";
            case SecondaryCellOverVoltageReleaseDelay::Seconds4:
                return "4s";
            case SecondaryCellOverVoltageReleaseDelay::Seconds8:
                return "8s";
            case SecondaryCellOverVoltageReleaseDelay::Seconds16:
                return "16s";
            default:
                return "<Invalid Secondary Cell Over Voltage Release>";
        }
    }

    enum class SecondaryCellUnderVoltageReleaseDelay : uint8_t {
        Seconds1,
        Seconds2,
        Seconds4,
        Seconds8
    };

    inline std::string to_string(SecondaryCellUnderVoltageReleaseDelay delay) {
        switch (delay) {
            case SecondaryCellUnderVoltageReleaseDelay::Seconds1:
                return "1s";
            case SecondaryCellUnderVoltageReleaseDelay::Seconds2:
                return "2s";
            case SecondaryCellUnderVoltageReleaseDelay::Seconds4:
                return "4s";
            case SecondaryCellUnderVoltageReleaseDelay::Seconds8:
                return "8s";
            default:
                return "<Invalid Secondary Cell Under Voltage Release>";
        }
    }

    struct SecondaryCellVoltageAndShortCircuitReleaseDelays {
        SecondaryCellOverVoltageReleaseDelay overVoltageReleaseDelay : 2;
        uint8_t padding1 : 2;
        SecondaryCellUnderVoltageReleaseDelay underVoltageReleaseDelay : 2;
        uint8_t padding2 : 2;
        uint8_t shortCircuitReleaseDelay;

        std::string to_string() {
            return std::format("Release Delays: Secondary Cell Over Voltage {}; Secondary Cell Under Voltage {}; Short Circuit {}",
                               jbdbms::to_string(overVoltageReleaseDelay), jbdbms::to_string(underVoltageReleaseDelay), shortCircuitReleaseDelay);
        }
    };

    struct ErrorCounts {
        uint16_t shortCircuitErrorCount;
        uint16_t chargeOverCurrentErrorCount;
        uint16_t dischargeOverCurrentErrorCount;
        uint16_t cellOverVoltageErrorCount;
        uint16_t cellUnderVoltageErrorCount;
        uint16_t chargeOverTemperatureErrorCount;
        uint16_t chargeUnderTemperatureErrorCount;
        uint16_t dischargeOverTemperatureErrorCount;
        uint16_t dischargeUnderTemperatureErrorCount;
        uint16_t packOverVoltageErrorCount;
        uint16_t packUnderVoltageErrorCount;

        std::string to_string() const {
            return std::format(
                "- Short Circuit: {}\n- Charge Over Current: {}\n- Over Current: {}\n- Cell Over Voltage: {}\n- Cell Under Voltage: {}\n- Charge Over "
                "Temperature: {}\n- Charge Under Temperature: {}\n- Discharge Over Temperature: {}\n- Discharge Under Temperature: {}\n- Pack Over Voltage: "
                "{}\n- Pack Under Voltage: {}",
                shortCircuitErrorCount, chargeOverCurrentErrorCount, dischargeOverCurrentErrorCount, cellOverVoltageErrorCount, cellUnderVoltageErrorCount,
                chargeOverTemperatureErrorCount, chargeUnderTemperatureErrorCount, dischargeOverTemperatureErrorCount, dischargeUnderTemperatureErrorCount,
                packOverVoltageErrorCount, packUnderVoltageErrorCount);
        }
    };
}  // namespace jbdbms
