# Demo_TouchGFX_FileX_LevelX_ThreadX is just a demo
![Picture](Docs\assets\IMG_20260321_144655.jpg)

## Board
- NUCLEO-STM32U083RC Board
- X-NUCLEO-GFX01M2 Board

## Development Tool
- STM32CubeMX
- STM32CubeIDE for VSCode
- TouchGFX Designer

## What is it?
The lower half of the external SPI FLASH on the board is formatted as FAT16 file system, and the upper half is used by TouchGFX. You can browse the files in the directory through the upper, lower and left buttons of Joystick. The left button is used to return to the previous directory, and the upper and lower buttons are used to navigate up and down. That's all.

板上外部SPI FLASH的下一半被格式化为了FAT16文件系统，上一半供TouchGFX使用。通过Joystick的上下左三个按键可以浏览目录里有哪些文件，左键用来返回上一级目录，上下按键用来上下导航。仅此而已。

## Execution Flow
![Execution FLow](Docs\assets\Screenshot_20260321_162630.png)