# EinkFootPedal
Schematics and PCB designs for a 3-layer ESP32-based Bluetooth (NimBLE) capacative touch board. 

> [!NOTE]
> *This project is still in progress, but the initial schematics and layout are included below.

## Features
* 3.3V Buck boost regulator using a TP63020 IC
* LiPo Charger with indicators using a BQ24090 IC
* USB-C-2.0 interface for programming and power
* GPIO headers for alternative uses

## Overview
The EinkFootPedal is meant to be used with the [EinkSheetMusic](https://github.com/PanagiotisMentis/EinkSheetMusic) display to turn pages wirelessly. Wireless signals can be sent to turn the page whenever a conductive material is brought in contact with the capacitive touch sensor on the foot pedal PCB. This will be a small piece of copper inside the shell for the foot pedal, and will be designed soon. The extra GPIO pins can be used to connect foot pedals together for different functions, such as page backwards and forwards, music piece selection, and screen contrast or resolution adjustments. 

Included in the repository: 
1. Altium project for the PCB
2. ESP32 NimBLE foot pedal code (using NimBLE-Arduino)

## Initial Schematic:
![main_schematic](./assets/schematic.png)

## Initial Layout:
<img src="./assets/layout.png" alt="layout screenshot" width="400"/>

## Top/Bottom View:
<p align="center">
<img src="./assets/layout_top.png" alt="layout top screenshot" width="300"/>
<img src="./assets/layout_bottom.png" alt="layout bottom screenshot" width="300"/>
</p>

##  Author
I'm Panagiotis Mentis and I developed this passion project as a solution to my music problems as a musician.

 Developer: Panagiotis Mentis - Sophomore, Electrical Engineering @ Virginia Tech
