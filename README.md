| Supported Targets | ESP32 | ESP32-C2 | ESP32-C3 | ESP32-C5 | ESP32-C6 | ESP32-C61 | ESP32-H2 | ESP32-H21 | ESP32-H4 | ESP32-P4 | ESP32-S2 | ESP32-S3 | Linux |
| ----------------- | ----- | -------- | -------- | -------- | -------- | --------- | -------- | --------- | -------- | -------- | -------- | -------- | ----- |

# JiaBaiDa BMS

Here's an implementation of JiaBaiDa's communication protocol for their battery management units.  It's able to read values in real time, and also write configuration.  It's *probably* able to do damage tothe BMS if you configure it wrong.  It's absolutely certainly able to configure the BMS to do unsafe things with your battery that absolutely could burn your house down.  I am absolutely not responsible for anything you do with it, including but not limited to burning your house down.