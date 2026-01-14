# RCWL Tests

Basic experiments and validation for the RCWL-0516 microwave motion sensor module.

This repository documents simple tests to verify module behavior and evaluate potential integration paths for future projects.

## Hardware

**Module:** RCWL-0516  
**Supply Voltage:** 5V recommended  
**Output:** Digital HIGH (motion) / LOW (idle)

### Pinout

| Pin | Function |
|-----|----------|
| VCC | 5V input |
| GND | Ground   |
| OUT | Motion output |
| CDS | Optional light-sensor input |
| 3V3 | 3.3V regulated output |

## Behavior Notes

- Output pulses high for approximately two seconds when motion is detected
- Senses motion through thin non-metallic materials
- Performance affected by RF noise and surrounding environment
- Requires additional logic for true occupancy detection or monitoring

## Planned Additions

- Event logging and timestamps
- Basic occupancy inference
- Comparison with PIR sensors
- ESP32 integration and telemetry
