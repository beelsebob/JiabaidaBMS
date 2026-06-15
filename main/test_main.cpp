/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "JbdBms.hpp"

#include <esp_log.h>

static const char* tag = "JbdBms";

using namespace jbdbms;

template <typename T>
void checkOptional(const std::optional<T>& opt, const char* msg) {
    if (!opt.has_value()) {
        ESP_LOGE(tag, "%s", msg);
        abort();
    }
}

extern "C" void app_main(void) {
    JbdBms bms;
    uint8_t retries = 0;

    std::optional<BatteryStatus> batteryStatus;
    while (!batteryStatus.has_value() && retries < 3) {
        batteryStatus = bms.readRegister<Register::BatteryStatus>();
        retries++;
    }
    if (!batteryStatus.has_value()) {
        printf("Failed to get battery status\n");
        return;
    }
    const BatteryStatus status = batteryStatus.value();
    printf("%s\n", status.to_string().c_str());

    const std::optional<CellInfo> cellInfo = bms.readRegister<Register::CellInfo>();
    if (!cellInfo.has_value()) {
        printf("Failed to get cell info\n");
        return;
    }
    const CellInfo cells = cellInfo.value();
    printf("%s\n", cells.to_string().c_str());

    bms.clearPassword();
    bms.enterFactoryMode();

    const std::optional<std::string> bmsName = bms.readRegister<Register::BmsName>();
    const std::optional<Quantity<float, AmpHour>> designedCapacity =
        bms.readRegister<Register::DesignedCapacity>().transform(unit_cast<AmpHour, float, Coulomb>);
    const std::optional<Quantity<float, AmpHour>> cycleCapacity = bms.readRegister<Register::CycleCapacity>().transform(unit_cast<AmpHour, float, Coulomb>);
    const std::optional<Quantity<float, Volt>> voltageAt100PercentCharge = bms.readRegister<Register::VoltageAt100PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt0PercentCharge = bms.readRegister<Register::VoltageAt0PercentCharge>();
    const std::optional<float> dischargeRate = bms.readRegister<Register::DischargeRate>();
    const std::optional<Date> manufacturingDate = bms.readRegister<Register::ManufacturingDate>();
    const std::optional<uint16_t> serialNumber = bms.readRegister<Register::SerialNumber>();
    const std::optional<uint16_t> cycleCount = bms.readRegister<Register::CycleCount>();
    const std::optional<Quantity<float, Celcius>> chargeOverTemperatureThreshold =
        bms.readRegister<Register::ChargeOverTemperatureThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> chargeOverTemperatureReleaseThreshold =
        bms.readRegister<Register::ChargeOverTemperatureReleaseThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> chargeUnderTemperatureThreshold =
        bms.readRegister<Register::ChargeUnderTemperatureThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> chargeUnderTemperatureReleaseThreshold =
        bms.readRegister<Register::ChargeUnderTemperatureReleaseThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> dischargeOverTemperatureThreshold =
        bms.readRegister<Register::DischargeOverTemperatureThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> dischargeOverTemperatureReleaseThreshold =
        bms.readRegister<Register::DischargeOverTemperatureReleaseThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> dischargeUnderTemperatureThreshold =
        bms.readRegister<Register::DischargeUnderTemperatureThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Celcius>> dischargeUnderTemperatureReleaseThreshold =
        bms.readRegister<Register::DischargeUnderTemperatureReleaseThreshold>().transform(unit_cast<Celcius, float, Kelvin>);
    const std::optional<Quantity<float, Volt>> packOverVoltageThreshold = bms.readRegister<Register::PackOverVoltageThreshold>();
    const std::optional<Quantity<float, Volt>> packOverVoltageReleaseThreshold = bms.readRegister<Register::PackOverVoltageReleaseThreshold>();
    const std::optional<Quantity<float, Volt>> packUnderVoltageThreshold = bms.readRegister<Register::PackUnderVoltageThreshold>();
    const std::optional<Quantity<float, Volt>> packUnderVoltageReleaseThreshold = bms.readRegister<Register::PackUnderVoltageReleaseThreshold>();
    const std::optional<Quantity<float, Volt>> cellOverVoltageThreshold = bms.readRegister<Register::CellOverVoltageThreshold>();
    const std::optional<Quantity<float, Volt>> cellOverVoltageReleaseThreshold = bms.readRegister<Register::CellOverVoltageReleaseThreshold>();
    const std::optional<Quantity<float, Volt>> cellUnderVoltageThreshold = bms.readRegister<Register::CellUnderVoltageThreshold>();
    const std::optional<Quantity<float, Volt>> cellUnderVoltageReleaseThreshold = bms.readRegister<Register::CellUnderVoltageReleaseThreshold>();
    const std::optional<Quantity<float, Amp>> chargeOverCurrentThreshold = bms.readRegister<Register::ChargeOverCurrentThreshold>();
    const std::optional<Quantity<float, Amp>> dischargeOverCurrentThreshold = bms.readRegister<Register::DischargeOverCurrentThreshold>();
    const std::optional<Quantity<float, Volt>> balanceStartVoltage = bms.readRegister<Register::BalanceStartVoltage>();
    const std::optional<Quantity<float, Volt>> balanceWindowVoltage = bms.readRegister<Register::BalanceWindowVoltage>();
    const std::optional<Quantity<float, Volt>> shuntResistorSize = bms.readRegister<Register::ShuntResistorSize>();
    const std::optional<FunctionConfiguration> functionConfiguration = bms.readRegister<Register::FunctionConfiguration>();
    const std::optional<TemperatureProbeEnableState> temperatureProbeEnableState = bms.readRegister<Register::TemperatureProbeEnableState>();
    const std::optional<uint16_t> cellCount = bms.readRegister<Register::CellCount>();
    const std::optional<Quantity<float, Volt>> voltageAt80PercentCharge = bms.readRegister<Register::VoltageAt80PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt60PercentCharge = bms.readRegister<Register::VoltageAt60PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt40PercentCharge = bms.readRegister<Register::VoltageAt40PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt20PercentCharge = bms.readRegister<Register::VoltageAt20PercentCharge>();
    const std::optional<Quantity<float, Volt>> secondaryCellOverVoltageThreshold = bms.readRegister<Register::SecondaryCellOverVoltageThreshold>();
    const std::optional<Quantity<float, Volt>> secondaryCellUnderVoltageThreshold = bms.readRegister<Register::SecondaryCellUnderVoltageThreshold>();
    const std::optional<ShortCircuitAndSecondaryOverCurrentSettings> shortCircuitAndSecondaryOverCurrentConfig =
        bms.readRegister<Register::ShortCircuitAndSecondaryOverCurrentConfig>();
    const std::optional<SecondaryCellVoltageAndShortCircuitReleaseDelays> secondaryCellVoltageAndShortCircuitReleaseDelays =
        bms.readRegister<Register::SecondaryCellVoltageAndShortCircuitReleaseDelays>();
    const std::optional<DelayPair> chargeTemperatureReleaseDelays = bms.readRegister<Register::ChargeTemperatureReleaseDelays>();
    const std::optional<DelayPair> dischargeTemperatureReleaseDelays = bms.readRegister<Register::DischargeTemperatureReleaseDelays>();
    const std::optional<DelayPair> packVoltageReleaseDelays = bms.readRegister<Register::PackVoltageReleaseDelays>();
    const std::optional<DelayPair> cellVoltageReleaseDelays = bms.readRegister<Register::CellVoltageReleaseDelays>();
    const std::optional<DelayPair> chargeOverCurrentDelays = bms.readRegister<Register::ChargeOverCurrentDelays>();
    const std::optional<DelayPair> dischargeOverCurrentDelays = bms.readRegister<Register::DischargeOverCurrentDelays>();
    const std::optional<Quantity<float, Volt>> voltageAt90PercentCharge = bms.readRegister<Register::VoltageAt90PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt70PercentCharge = bms.readRegister<Register::VoltageAt70PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt50PercentCharge = bms.readRegister<Register::VoltageAt50PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt30PercentCharge = bms.readRegister<Register::VoltageAt30PercentCharge>();
    const std::optional<Quantity<float, Volt>> voltageAt10PercentCharge = bms.readRegister<Register::VoltageAt10PercentCharge>();
    const std::optional<std::string> manufacturerName = bms.readRegister<Register::ManufacturerName>();
    const std::optional<std::string> deviceName = bms.readRegister<Register::DeviceName>();
    const std::optional<std::string> barcode = bms.readRegister<Register::Barcode>();
    const std::optional<ErrorCounts> errorCounts = bms.readRegister<Register::ErrorCounts>();

    checkOptional(bmsName, "Failed to get BMS Name");
    checkOptional(designedCapacity, "Failed to get designed capacity");
    checkOptional(cycleCapacity, "Failed to get cycle capacity");
    checkOptional(voltageAt100PercentCharge, "Failed to get voltage at 100%% charge");
    checkOptional(voltageAt0PercentCharge, "Failed to get voltage at 0%% charge");
    checkOptional(dischargeRate, "Failed to get discharge rate");
    checkOptional(manufacturingDate, "Failed to get manufacturing date");
    checkOptional(serialNumber, "Failed to get serial number");
    checkOptional(cycleCount, "Failed to get cycle count");
    checkOptional(chargeOverTemperatureThreshold, "Failed to get charging over temperature threshold");
    checkOptional(chargeOverTemperatureReleaseThreshold, "Failed to get charging over temperature release threshold");
    checkOptional(chargeUnderTemperatureThreshold, "Failed to get charging under temperature threshold");
    checkOptional(chargeUnderTemperatureReleaseThreshold, "Failed to get charging under temperature release threshold");
    checkOptional(dischargeOverTemperatureThreshold, "Failed to get discharging over temperature threshold");
    checkOptional(dischargeOverTemperatureReleaseThreshold, "Failed to get discharging over temperature release threshold");
    checkOptional(dischargeUnderTemperatureThreshold, "Failed to get discharging under temperature threshold");
    checkOptional(dischargeUnderTemperatureReleaseThreshold, "Failed to get discharging under temperature release threshold");
    checkOptional(packOverVoltageThreshold, "Failed to get pack over voltage threshold");
    checkOptional(packOverVoltageReleaseThreshold, "Failed to get pack over voltage release threshold");
    checkOptional(packUnderVoltageThreshold, "Failed to get pack under voltage threshold");
    checkOptional(packUnderVoltageReleaseThreshold, "Failed to get pack under voltage release threshold");
    checkOptional(cellOverVoltageThreshold, "Failed to get cell over voltage threshold");
    checkOptional(cellOverVoltageReleaseThreshold, "Failed to get cell over voltage release threshold");
    checkOptional(cellUnderVoltageThreshold, "Failed to get cell under voltage threshold");
    checkOptional(cellUnderVoltageReleaseThreshold, "Failed to get cell under voltage release threshold");
    checkOptional(chargeOverCurrentThreshold, "Failed to get charge over current threshold");
    checkOptional(dischargeOverCurrentThreshold, "Failed to get discharge over current threshold");
    checkOptional(balanceStartVoltage, "Failed to get balance start voltage");
    checkOptional(balanceWindowVoltage, "Failed to get balance window voltage");
    checkOptional(shuntResistorSize, "Failed to get shunt resistor size");
    checkOptional(functionConfiguration, "Failed to get function configuration");
    checkOptional(temperatureProbeEnableState, "Failed to get temperature probe enable states");
    checkOptional(cellCount, "Failed to get cell count");
    checkOptional(voltageAt80PercentCharge, "Failed to get voltage at 80\% charge");
    checkOptional(voltageAt60PercentCharge, "Failed to get voltage at 60\% charge");
    checkOptional(voltageAt40PercentCharge, "Failed to get voltage at 40\% charge");
    checkOptional(voltageAt20PercentCharge, "Failed to get voltage at 20\% charge");
    checkOptional(secondaryCellOverVoltageThreshold, "Failed to get secondary cell over voltage threshold");
    checkOptional(secondaryCellUnderVoltageThreshold, "Failed to get secondary cell under voltage threshold");
    checkOptional(shortCircuitAndSecondaryOverCurrentConfig, "Failed to get short circuit and secondary over current configuration");
    checkOptional(secondaryCellVoltageAndShortCircuitReleaseDelays, "Failed to get secondary cell voltage and short circuit release delays");
    checkOptional(chargeTemperatureReleaseDelays, "Failed to get charging temperature release delays");
    checkOptional(dischargeTemperatureReleaseDelays, "Failed to get discharging temperature release delayis");
    checkOptional(packVoltageReleaseDelays, "Failed to get pack voltage release delays");
    checkOptional(cellVoltageReleaseDelays, "Failed to get cell voltage release delays");
    checkOptional(chargeOverCurrentDelays, "Failed to get charging over current delays");
    checkOptional(dischargeOverCurrentDelays, "Failed to get discharging over current delays");
    checkOptional(voltageAt90PercentCharge, "Failed to get voltage at 90\% charge");
    checkOptional(voltageAt70PercentCharge, "Failed to get voltage at 70\% charge");
    checkOptional(voltageAt50PercentCharge, "Failed to get voltage at 50\% charge");
    checkOptional(voltageAt30PercentCharge, "Failed to get voltage at 30\% charge");
    checkOptional(voltageAt10PercentCharge, "Failed to get voltage at 10\% charge");
    checkOptional(manufacturerName, "Failed to get manufacturer name");
    checkOptional(deviceName, "Failed to get device name");
    checkOptional(barcode, "Failed to get barcode");
    checkOptional(errorCounts, "Failed to get error counts");

    printf("BMS Name: %s\n", bmsName->c_str());
    printf("Design Capacity: %s\n", designedCapacity->to_string().c_str());
    printf("Cycle Capacity: %s\n", cycleCapacity->to_string().c_str());
    printf("Idle Discharge Rate: %.1f%%/h\n", *dischargeRate);
    printf("Manufacturing Date: %s\n", manufacturingDate->to_string().c_str());
    printf("Serial Number: %u\n", *serialNumber);
    printf("Cycle Count: %u\n", *cycleCount);
    printf("Temprature Thresholds:\n");
    printf("- Charging Over Temperature Threshold: %s\n", chargeOverTemperatureThreshold->to_string().c_str());
    printf("- Charging Over Temperature Threshold (Release): %s\n", chargeOverTemperatureReleaseThreshold->to_string().c_str());
    printf("- Charging Under Temperature Threshold: %s\n", chargeUnderTemperatureThreshold->to_string().c_str());
    printf("- Charging Under Temperature Threshold (Release): %s\n", chargeUnderTemperatureReleaseThreshold->to_string().c_str());
    printf("- Discharging Over Temperature Threshold: %s\n", dischargeOverTemperatureThreshold->to_string().c_str());
    printf("- Discharging Over Temperature Threshold (Release): %s\n", dischargeOverTemperatureReleaseThreshold->to_string().c_str());
    printf("- Discharging Under Temperature Threshold: %s\n", dischargeUnderTemperatureThreshold->to_string().c_str());
    printf("- Discharging Under Temperature Threshold (Release): %s\n", dischargeUnderTemperatureReleaseThreshold->to_string().c_str());
    printf("Voltage Thresholds:\n");
    printf("- Pack Over Voltage Threshold: %s\n", packOverVoltageThreshold->to_string().c_str());
    printf("- Pack Over Voltage Threshold (Release): %s\n", packOverVoltageReleaseThreshold->to_string().c_str());
    printf("- Pack Under Voltage Threshold: %s\n", packOverVoltageThreshold->to_string().c_str());
    printf("- Pack Under Voltage Threshold (Release): %s\n", packOverVoltageReleaseThreshold->to_string().c_str());
    printf("- Cell Over Voltage Threshold: %s\n", cellOverVoltageThreshold->to_string().c_str());
    printf("- Cell Over Voltage Threshold (Release): %s\n", cellOverVoltageReleaseThreshold->to_string().c_str());
    printf("- Cell Under Voltage Threshold: %s\n", cellUnderVoltageThreshold->to_string().c_str());
    printf("- Cell Under Voltage Threshold (Release): %s\n", cellUnderVoltageReleaseThreshold->to_string().c_str());
    printf("Current Thresholds:\n");
    printf("- Charging Over Current Threshold: %s\n", chargeOverCurrentThreshold->to_string().c_str());
    printf("- Discharging Over Current Threshold: %s\n", dischargeOverCurrentThreshold->to_string().c_str());
    printf("Balance Start Voltage: %s\n", balanceStartVoltage->to_string().c_str());
    printf("Balance Window Voltage: %s\n", balanceWindowVoltage->to_string().c_str());
    printf("Shunt Resistor Size: %s\n", shuntResistorSize->to_string().c_str());
    printf("Function Configuration: %s\n", functionConfiguration->to_string().c_str());
    printf("Temperature Probe Enable State: %s\n", temperatureProbeEnableState->to_string().c_str());
    printf("Cell Count: %u\n", *cellCount);
    printf("Pack voltages at SoC key frames:\n");
    printf("- 100%%: %s\n", voltageAt100PercentCharge->to_string().c_str());
    printf("- 90%%: %s\n", voltageAt90PercentCharge->to_string().c_str());
    printf("- 80%%: %s\n", voltageAt80PercentCharge->to_string().c_str());
    printf("- 70%%: %s\n", voltageAt70PercentCharge->to_string().c_str());
    printf("- 60%%: %s\n", voltageAt60PercentCharge->to_string().c_str());
    printf("- 50%%: %s\n", voltageAt50PercentCharge->to_string().c_str());
    printf("- 40%%: %s\n", voltageAt40PercentCharge->to_string().c_str());
    printf("- 30%%: %s\n", voltageAt30PercentCharge->to_string().c_str());
    printf("- 20%%: %s\n", voltageAt20PercentCharge->to_string().c_str());
    printf("- 10%%: %s\n", voltageAt10PercentCharge->to_string().c_str());
    printf("- 0%%: %s\n", voltageAt0PercentCharge->to_string().c_str());
    printf("Secondary Cell Over Voltage Threshold: %s\n", secondaryCellOverVoltageThreshold->to_string().c_str());
    printf("Secondary Cell Under Voltage Threshold: %s\n", secondaryCellUnderVoltageThreshold->to_string().c_str());
    printf("Short Circuit & Secondary Over Current Config: %s\n", shortCircuitAndSecondaryOverCurrentConfig->to_string().c_str());
    printf("Delay Configuration:\n");
    printf("- Charging Under Temperature Error Release Delay: %us\n", chargeTemperatureReleaseDelays->first);
    printf("- Charging Over Temperature Error Release Delay: %us\n", chargeTemperatureReleaseDelays->second);
    printf("- Discharging Under Temperature Error Release Delay: %us\n", dischargeTemperatureReleaseDelays->first);
    printf("- Discharging Over Temperature Error Release Delay: %us\n", dischargeTemperatureReleaseDelays->second);
    printf("- Pack Under Voltage Error Release Delay: %us\n", packVoltageReleaseDelays->first);
    printf("- Pack Over Voltage Error Release Delay: %us\n", packVoltageReleaseDelays->second);
    printf("- Cell Under Voltage Error Release Delay: %us\n", cellVoltageReleaseDelays->first);
    printf("- Cell Over Voltage Error Release Delay: %us\n", cellVoltageReleaseDelays->second);
    printf("- Charging Over Current Error Delay: %us\n", chargeOverCurrentDelays->first);
    printf("- Charging Over Current Error Release Delay: %us\n", chargeOverCurrentDelays->second);
    printf("- Discharging Over Current Error Delay: %us\n", dischargeOverCurrentDelays->first);
    printf("- DisCharging Over Current Error Release Delay: %us\n", dischargeOverCurrentDelays->second);
    printf("Manufacturer Name: %s\n", manufacturerName->c_str());
    printf("Barcode: %s\n", barcode->c_str());
    printf("Error Counts:\n");
    printf("%s\n", errorCounts->to_string().c_str());
}
