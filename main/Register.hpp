#pragma once

#include "Codec.hpp"
#include "Types.hpp"

#include <string>

namespace jbdbms {
    enum class Register {
        CommandEnterFactoryMode = 0x00,
        CommandExitFactoryMode = 0x01,
        BatteryStatus = 0x03,
        CellInfo = 0x04,
        BmsName = 0x05,
        CommandUsePassword = 0x06,
        CommandSetPassword = 0x07,
        CommandClearPassword = 0x09,
        DesignedCapacity = 0x10,
        CycleCapacity = 0x11,
        VoltageAt100PercentCharge = 0x12,
        VoltageAt0PercentCharge = 0x13,
        DischargeRate = 0x14,
        ManufacturingDate = 0x15,
        SerialNumber = 0x16,
        CycleCount = 0x17,
        ChargeOverTemperatureThreshold = 0x18,
        ChargeOverTemperatureReleaseThreshold = 0x19,
        ChargeUnderTemperatureThreshold = 0x1a,
        ChargeUnderTemperatureReleaseThreshold = 0x1b,
        DischargeOverTemperatureThreshold = 0x1c,
        DischargeOverTemperatureReleaseThreshold = 0x1d,
        DischargeUnderTemperatureThreshold = 0x1e,
        DischargeUnderTemperatureReleaseThreshold = 0x1f,
        PackOverVoltageThreshold = 0x20,
        PackOverVoltageReleaseThreshold = 0x21,
        PackUnderVoltageThreshold = 0x22,
        PackUnderVoltageReleaseThreshold = 0x23,
        CellOverVoltageThreshold = 0x24,
        CellOverVoltageReleaseThreshold = 0x25,
        CellUnderVoltageThreshold = 0x26,
        CellUnderVoltageReleaseThreshold = 0x27,
        ChargeOverCurrentThreshold = 0x28,
        DischargeOverCurrentThreshold = 0x29,
        BalanceStartVoltage = 0x2a,
        BalanceWindowVoltage = 0x2b,
        ShuntResistorSize = 0x2c,
        FunctionConfiguration = 0x2d,
        TemperatureProbeEnableState = 0x2e,
        CellCount = 0x2f,
        FETControl = 0x30,
        LEDTimer = 0x31,
        VoltageAt80PercentCharge = 0x32,
        VoltageAt60PercentCharge = 0x33,
        VoltageAt40PercentCharge = 0x34,
        VoltageAt20PercentCharge = 0x35,
        SecondaryCellOverVoltageThreshold = 0x36,
        SecondaryCellUnderVoltageThreshold = 0x37,
        ShortCircuitAndSecondaryOverCurrentConfig = 0x38,
        SecondaryCellVoltageAndShortCircuitReleaseDelays = 0x39,
        ChargeTemperatureReleaseDelays = 0x3a,
        DischargeTemperatureReleaseDelays = 0x3b,
        PackVoltageReleaseDelays = 0x3c,
        CellVoltageReleaseDelays = 0x3d,
        ChargeOverCurrentDelays = 0x3e,
        DischargeOverCurrentDelays = 0x3f,
        VoltageAt90PercentCharge = 0x42,
        VoltageAt70PercentCharge = 0x43,
        VoltageAt50PercentCharge = 0x44,
        VoltageAt30PercentCharge = 0x45,
        VoltageAt10PercentCharge = 0x46,
        ManufacturerName = 0xa0,
        DeviceName = 0xa1,
        Barcode = 0xa2,
        ErrorCounts = 0xaa,
        CommandCalibrateIdleCurrent = 0xad,
        CommandCalibrateChargeCurrent = 0xae,
        CommandCalibrateDischargeCurrent = 0xaf,
        CommandCalibrateCell0Voltage = 0xb0,
        CommandCalibrateCell1Voltage = 0xb1,
        CommandCalibrateCell2Voltage = 0xb2,
        CommandCalibrateCell3Voltage = 0xb3,
        CommandCalibrateCell4Voltage = 0xb4,
        CommandCalibrateCell5Voltage = 0xb5,
        CommandCalibrateCell6Voltage = 0xb6,
        CommandCalibrateCell7Voltage = 0xb7,
        CommandCalibrateCell8Voltage = 0xb8,
        CommandCalibrateCell9Voltage = 0xb9,
        CommandCalibrateCell10Voltage = 0xba,
        CommandCalibrateCell11Voltage = 0xbb,
        CommandCalibrateCell12Voltage = 0xbc,
        CommandCalibrateCell13Voltage = 0xbd,
        CommandCalibrateCell14Voltage = 0xbe,
        CommandCalibrateCell15Voltage = 0xbf,
        CommandCalibrateCell16Voltage = 0xc0,
        CommandCalibrateCell17Voltage = 0xc1,
        CommandCalibrateCell18Voltage = 0xc2,
        CommandCalibrateCell19Voltage = 0xc3,
        CommandCalibrateCell20Voltage = 0xc4,
        CommandCalibrateCell21Voltage = 0xc5,
        CommandCalibrateCell22Voltage = 0xc6,
        CommandCalibrateCell23Voltage = 0xc7,
        CommandCalibrateCell24Voltage = 0xc8,
        CommandCalibrateCell25Voltage = 0xc9,
        CommandCalibrateCell26Voltage = 0xca,
        CommandCalibrateCell27Voltage = 0xcb,
        CommandCalibrateCell28Voltage = 0xcc,
        CommandCalibrateCell29Voltage = 0xcd,
        CommandCalibrateCell30Voltage = 0xce,
        CommandCalibrateCell31Voltage = 0xcf,
        CommandCalibrateTemperatureProbe0 = 0xd0,
        CommandCalibrateTemperatureProbe1 = 0xd1,
        CommandCalibrateTemperatureProbe2 = 0xd2,
        CommandCalibrateTemperatureProbe3 = 0xd3,
        CommandCalibrateTemperatureProbe4 = 0xd4,
        CommandCalibrateTemperatureProbe5 = 0xd5,
        CommandCalibrateTemperatureProbe6 = 0xd6,
        CommandCalibrateTemperatureProbe7 = 0xd7,
        CapacityRemaining = 0xe0,
        CommandFETControl = 0xe1,
        CommandBalanceCells = 0xe2,
    };

    inline std::string to_string(Register registerAddress) {
        switch (registerAddress) {
            case Register::CommandEnterFactoryMode:
                return "CommandEnterFactoryMode";
            case Register::CommandExitFactoryMode:
                return "CommandExitFactoryMode";
            case Register::BatteryStatus:
                return "BatteryStatus";
            case Register::CellInfo:
                return "CellInfo";
            case Register::BmsName:
                return "BmsName";
            case Register::CommandUsePassword:
                return "CommandUsePassword";
            case Register::CommandSetPassword:
                return "CommandSetPassword";
            case Register::CommandClearPassword:
                return "CommandClearPassword";
            case Register::DesignedCapacity:
                return "DesignedCapacity";
            case Register::CycleCapacity:
                return "CycleCapacity";
            case Register::VoltageAt100PercentCharge:
                return "VoltageAt100PercentCharge";
            case Register::VoltageAt0PercentCharge:
                return "VoltageAt0PercentCharge";
            case Register::DischargeRate:
                return "DischargeRate";
            case Register::ManufacturingDate:
                return "ManufacturingDate";
            case Register::SerialNumber:
                return "SerialNumber";
            case Register::CycleCount:
                return "CycleCount";
            case Register::ChargeOverTemperatureThreshold:
                return "ChargeOverTemperatureThreshold";
            case Register::ChargeOverTemperatureReleaseThreshold:
                return "ChargeOverTemperatureReleaseThreshold";
            case Register::ChargeUnderTemperatureThreshold:
                return "ChargeUnderTemperatureThreshold";
            case Register::ChargeUnderTemperatureReleaseThreshold:
                return "ChargeUnderTemperatureReleaseThreshold";
            case Register::DischargeOverTemperatureThreshold:
                return "DischargeOverTemperatureThreshold";
            case Register::DischargeOverTemperatureReleaseThreshold:
                return "DischargeOverTemperatureReleaseThreshold";
            case Register::DischargeUnderTemperatureThreshold:
                return "DischargeUnderTemperatureThreshold";
            case Register::DischargeUnderTemperatureReleaseThreshold:
                return "DischargeUnderTemperatureReleaseThreshold";
            case Register::PackOverVoltageThreshold:
                return "PackOverVoltageThreshold";
            case Register::PackOverVoltageReleaseThreshold:
                return "PackOverVoltageReleaseThreshold";
            case Register::PackUnderVoltageThreshold:
                return "PackUnderVoltageThreshold";
            case Register::PackUnderVoltageReleaseThreshold:
                return "PackUnderVoltageReleaseThreshold";
            case Register::CellOverVoltageThreshold:
                return "CellOverVoltageThreshold";
            case Register::CellOverVoltageReleaseThreshold:
                return "CellOverVoltageReleaseThreshold";
            case Register::CellUnderVoltageThreshold:
                return "CellUnderVoltageThreshold";
            case Register::CellUnderVoltageReleaseThreshold:
                return "CellUnderVoltageReleaseThreshold";
            case Register::ChargeOverCurrentThreshold:
                return "ChargeOverCurrentThreshold";
            case Register::DischargeOverCurrentThreshold:
                return "DischargeOverCurrentThreshold";
            case Register::BalanceStartVoltage:
                return "BalanceStartVoltage";
            case Register::BalanceWindowVoltage:
                return "BalanceWindowVoltage";
            case Register::ShuntResistorSize:
                return "ShuntResistorSize";
            case Register::FunctionConfiguration:
                return "FunctionConfiguration";
            case Register::TemperatureProbeEnableState:
                return "TemperatureProbeEnableState";
            case Register::CellCount:
                return "CellCount";
            case Register::FETControl:
                return "FETControl";
            case Register::LEDTimer:
                return "LEDTimer";
            case Register::VoltageAt80PercentCharge:
                return "VoltageAt80PercentCharge";
            case Register::VoltageAt60PercentCharge:
                return "VoltageAt60PercentCharge";
            case Register::VoltageAt40PercentCharge:
                return "VoltageAt40PercentCharge";
            case Register::VoltageAt20PercentCharge:
                return "VoltageAt20PercentCharge";
            case Register::SecondaryCellOverVoltageThreshold:
                return "SecondaryCellOverVoltageThreshold";
            case Register::SecondaryCellUnderVoltageThreshold:
                return "SecondaryCellUnderVoltageThreshold";
            case Register::ShortCircuitAndSecondaryOverCurrentConfig:
                return "ShortCircuitAndSecondaryOverCurrentConfig";
            case Register::SecondaryCellVoltageAndShortCircuitReleaseDelays:
                return "SecondaryCellVoltageAndShortCircuitReleaseDelays";
            case Register::ChargeTemperatureReleaseDelays:
                return "ChargeTemperatureReleaseDelays";
            case Register::DischargeTemperatureReleaseDelays:
                return "DischargeTemperatureReleaseDelays";
            case Register::PackVoltageReleaseDelays:
                return "PackVoltageReleaseDelays";
            case Register::CellVoltageReleaseDelays:
                return "CellVoltageReleaseDelays";
            case Register::ChargeOverCurrentDelays:
                return "ChargeOverCurrentDelays";
            case Register::DischargeOverCurrentDelays:
                return "DischargeOverCurrentDelays";
            case Register::VoltageAt90PercentCharge:
                return "VoltageAt90PercentCharge";
            case Register::VoltageAt70PercentCharge:
                return "VoltageAt70PercentCharge";
            case Register::VoltageAt50PercentCharge:
                return "VoltageAt50PercentCharge";
            case Register::VoltageAt30PercentCharge:
                return "VoltageAt30PercentCharge";
            case Register::VoltageAt10PercentCharge:
                return "VoltageAt10PercentCharge";
            case Register::ManufacturerName:
                return "ManufacturerName";
            case Register::DeviceName:
                return "DeviceName";
            case Register::Barcode:
                return "Barcode";
            case Register::ErrorCounts:
                return "ErrorCounts";
            case Register::CommandCalibrateIdleCurrent:
                return "CommandCalibrateIdleCurrent";
            case Register::CommandCalibrateChargeCurrent:
                return "CommandCalibrateChargeCurrent";
            case Register::CommandCalibrateDischargeCurrent:
                return "CommandCalibrateDischargeCurrent";
            case Register::CommandCalibrateCell0Voltage:
                return "CommandCalibrateCell0Voltage";
            case Register::CommandCalibrateCell1Voltage:
                return "CommandCalibrateCell1Voltage";
            case Register::CommandCalibrateCell2Voltage:
                return "CommandCalibrateCell2Voltage";
            case Register::CommandCalibrateCell3Voltage:
                return "CommandCalibrateCell3Voltage";
            case Register::CommandCalibrateCell4Voltage:
                return "CommandCalibrateCell4Voltage";
            case Register::CommandCalibrateCell5Voltage:
                return "CommandCalibrateCell5Voltage";
            case Register::CommandCalibrateCell6Voltage:
                return "CommandCalibrateCell6Voltage";
            case Register::CommandCalibrateCell7Voltage:
                return "CommandCalibrateCell7Voltage";
            case Register::CommandCalibrateCell8Voltage:
                return "CommandCalibrateCell8Voltage";
            case Register::CommandCalibrateCell9Voltage:
                return "CommandCalibrateCell9Voltage";
            case Register::CommandCalibrateCell10Voltage:
                return "CommandCalibrateCell10Voltage";
            case Register::CommandCalibrateCell11Voltage:
                return "CommandCalibrateCell11Voltage";
            case Register::CommandCalibrateCell12Voltage:
                return "CommandCalibrateCell12Voltage";
            case Register::CommandCalibrateCell13Voltage:
                return "CommandCalibrateCell13Voltage";
            case Register::CommandCalibrateCell14Voltage:
                return "CommandCalibrateCell14Voltage";
            case Register::CommandCalibrateCell15Voltage:
                return "CommandCalibrateCell15Voltage";
            case Register::CommandCalibrateCell16Voltage:
                return "CommandCalibrateCell16Voltage";
            case Register::CommandCalibrateCell17Voltage:
                return "CommandCalibrateCell17Voltage";
            case Register::CommandCalibrateCell18Voltage:
                return "CommandCalibrateCell18Voltage";
            case Register::CommandCalibrateCell19Voltage:
                return "CommandCalibrateCell19Voltage";
            case Register::CommandCalibrateCell20Voltage:
                return "CommandCalibrateCell20Voltage";
            case Register::CommandCalibrateCell21Voltage:
                return "CommandCalibrateCell21Voltage";
            case Register::CommandCalibrateCell22Voltage:
                return "CommandCalibrateCell22Voltage";
            case Register::CommandCalibrateCell23Voltage:
                return "CommandCalibrateCell23Voltage";
            case Register::CommandCalibrateCell24Voltage:
                return "CommandCalibrateCell24Voltage";
            case Register::CommandCalibrateCell25Voltage:
                return "CommandCalibrateCell25Voltage";
            case Register::CommandCalibrateCell26Voltage:
                return "CommandCalibrateCell26Voltage";
            case Register::CommandCalibrateCell27Voltage:
                return "CommandCalibrateCell27Voltage";
            case Register::CommandCalibrateCell28Voltage:
                return "CommandCalibrateCell28Voltage";
            case Register::CommandCalibrateCell29Voltage:
                return "CommandCalibrateCell29Voltage";
            case Register::CommandCalibrateCell30Voltage:
                return "CommandCalibrateCell30Voltage";
            case Register::CommandCalibrateCell31Voltage:
                return "CommandCalibrateCell31Voltage";
            case Register::CommandCalibrateTemperatureProbe0:
                return "CommandCalibrateTemperatureProbe0";
            case Register::CommandCalibrateTemperatureProbe1:
                return "CommandCalibrateTemperatureProbe1";
            case Register::CommandCalibrateTemperatureProbe2:
                return "CommandCalibrateTemperatureProbe2";
            case Register::CommandCalibrateTemperatureProbe3:
                return "CommandCalibrateTemperatureProbe3";
            case Register::CommandCalibrateTemperatureProbe4:
                return "CommandCalibrateTemperatureProbe4";
            case Register::CommandCalibrateTemperatureProbe5:
                return "CommandCalibrateTemperatureProbe5";
            case Register::CommandCalibrateTemperatureProbe6:
                return "CommandCalibrateTemperatureProbe6";
            case Register::CommandCalibrateTemperatureProbe7:
                return "CommandCalibrateTemperatureProbe7";
            case Register::CapacityRemaining:
                return "CapacityRemaining";
            case Register::CommandFETControl:
                return "CommandFETControl";
            case Register::CommandBalanceCells:
                return "CommandBalanceCells";
            default:
                return "<Unknown Register>";
        }
    }

    template <Register RegAddr>
    struct RegisterInfo {};

    template <>
    struct RegisterInfo<Register::CommandEnterFactoryMode> {
        using type = bool;
        static constexpr AvailableModes availableModes = AvailableModes::WriteOnly;
        static constexpr Codec<type> codec = enterFactoryModeCodec;
    };

    template <>
    struct RegisterInfo<Register::CommandExitFactoryMode> {
        using type = bool;
        static constexpr AvailableModes availableModes = AvailableModes::WriteOnly;
        static constexpr Codec<type> codec = exitFactoryModeCodec;
    };

    template <>
    struct RegisterInfo<Register::BatteryStatus> {
        using type = BatteryStatus;
        static constexpr AvailableModes availableModes = AvailableModes::ReadOnly;
        static constexpr Codec<type> codec = batteryStatusCodec;
    };

    template <>
    struct RegisterInfo<Register::CellInfo> {
        using type = CellInfo;
        static constexpr AvailableModes availableModes = AvailableModes::ReadOnly;
        static constexpr Codec<type> codec = cellInfoCodec;
    };

    template <>
    struct RegisterInfo<Register::BmsName> {
        using type = std::string;
        static constexpr AvailableModes availableModes = AvailableModes::ReadOnly;
        static constexpr Codec<type> codec = pascalStringCodec;
    };

    template <>
    struct RegisterInfo<Register::CommandUsePassword> {
        using type = std::string;
        static constexpr AvailableModes availableModes = AvailableModes::WriteOnly;
        static constexpr Codec<type> codec = pascalStringCodec;
    };

    template <>
    struct RegisterInfo<Register::CommandSetPassword> {
        using type = std::pair<std::string, std::string>;
        static constexpr AvailableModes availableModes = AvailableModes::WriteOnly;
        static constexpr Codec<type> codec = setPasswordCodec;
    };

    template <>
    struct RegisterInfo<Register::CommandClearPassword> {
        using type = bool;
        static constexpr AvailableModes availableModes = AvailableModes::WriteOnly;
        static constexpr Codec<type> codec = clearPasswordCodec;
    };

    template <>
    struct RegisterInfo<Register::DesignedCapacity> {
        using type = Coulombf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = centiAmpHoursCodec;
    };

    template <>
    struct RegisterInfo<Register::CycleCapacity> {
        using type = Coulombf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = centiAmpHoursCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt100PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt0PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeRate> {
        using type = float;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = permilleCodec;
    };

    template <>
    struct RegisterInfo<Register::ManufacturingDate> {
        using type = Date;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = dateCodec;
    };

    template <>
    struct RegisterInfo<Register::SerialNumber> {
        using type = uint16_t;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = intCodec<uint16_t>;
    };

    template <>
    struct RegisterInfo<Register::CycleCount> {
        using type = uint16_t;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = intCodec<uint16_t>;
    };

    template <>
    struct RegisterInfo<Register::ChargeOverTemperatureThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::ChargeOverTemperatureReleaseThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::ChargeUnderTemperatureThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::ChargeUnderTemperatureReleaseThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeOverTemperatureThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeOverTemperatureReleaseThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeUnderTemperatureThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeUnderTemperatureReleaseThreshold> {
        using type = Kelvinf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = deciKelvinCodec;
    };

    template <>
    struct RegisterInfo<Register::PackOverVoltageThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = centiVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::PackOverVoltageReleaseThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = centiVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::PackUnderVoltageThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = centiVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::PackUnderVoltageReleaseThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = centiVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::CellOverVoltageThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::CellOverVoltageReleaseThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::CellUnderVoltageThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::CellUnderVoltageReleaseThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::ChargeOverCurrentThreshold> {
        using type = Ampf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = signedCentiAmpsCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeOverCurrentThreshold> {
        using type = Ampf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = signedCentiAmpsCodec;
    };

    template <>
    struct RegisterInfo<Register::BalanceStartVoltage> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = signedMilliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::BalanceWindowVoltage> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::ShuntResistorSize> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::FunctionConfiguration> {
        using type = FunctionConfiguration;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = functionConfigurationCodec;
    };

    template <>
    struct RegisterInfo<Register::TemperatureProbeEnableState> {
        using type = TemperatureProbeEnableState;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = temperatureProbeEnableStateCodec;
    };

    template <>
    struct RegisterInfo<Register::CellCount> {
        using type = uint16_t;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = intCodec<uint16_t>;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt80PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt60PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt40PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt20PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::SecondaryCellOverVoltageThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::SecondaryCellUnderVoltageThreshold> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::ShortCircuitAndSecondaryOverCurrentConfig> {
        using type = ShortCircuitAndSecondaryOverCurrentSettings;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = shortCircuitAndSecondaryOverCurrentSettingsCodec;
    };

    template <>
    struct RegisterInfo<Register::SecondaryCellVoltageAndShortCircuitReleaseDelays> {
        using type = SecondaryCellVoltageAndShortCircuitReleaseDelays;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = secondaryCellVoltageAndShortCircuitReleaseDelaysCodec;
    };

    template <>
    struct RegisterInfo<Register::ChargeTemperatureReleaseDelays> {
        using type = DelayPair;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = delayPairCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeTemperatureReleaseDelays> {
        using type = DelayPair;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = delayPairCodec;
    };

    template <>
    struct RegisterInfo<Register::PackVoltageReleaseDelays> {
        using type = DelayPair;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = delayPairCodec;
    };

    template <>
    struct RegisterInfo<Register::CellVoltageReleaseDelays> {
        using type = DelayPair;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = delayPairCodec;
    };

    template <>
    struct RegisterInfo<Register::ChargeOverCurrentDelays> {
        using type = DelayPair;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = delayPairCodec;
    };

    template <>
    struct RegisterInfo<Register::DischargeOverCurrentDelays> {
        using type = DelayPair;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = delayPairCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt90PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt70PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt50PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt30PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::VoltageAt10PercentCharge> {
        using type = Voltf;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = milliVoltsCodec;
    };

    template <>
    struct RegisterInfo<Register::ManufacturerName> {
        using type = std::string;
        static constexpr AvailableModes availableModes = AvailableModes::ReadOnly;
        static constexpr Codec<type> codec = pascalStringCodec;
    };

    template <>
    struct RegisterInfo<Register::DeviceName> {
        using type = std::string;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = pascalStringCodec;
    };

    template <>
    struct RegisterInfo<Register::Barcode> {
        using type = std::string;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = pascalStringCodec;
    };

    template <>
    struct RegisterInfo<Register::ErrorCounts> {
        using type = ErrorCounts;
        static constexpr AvailableModes availableModes = AvailableModes::ReadWrite;
        static constexpr Codec<type> codec = errorCountsCodec;
    };
}  // namespace jbdbms
