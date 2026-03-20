#ifndef MODEL_HPP
#define MODEL_HPP

#include <touchgfx/Unicode.hpp>
#include "fx_api.h"


class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();
protected:
    ModelListener* modelListener;

public:
    int8_t fileNameList[10][21]; // 21个字符用于存储字符串，最后一个字符是结束符

    uint8_t fileNum;

    int8_t currentPath[50] = "\\";

    int16_t focusIndex;

    uint8_t focusType; // 0: file, 1: directory

    uint8_t focusInfo[10]; //0 unfocus, 1 focus
    
    void updateFileNameList();

    void updateCurrentPath();

    void updateFocusIndex(int8_t change);

    void setFocusIndex(int8_t newIndex);

    void updateFocusType();

    void setFocusInfo(uint8_t index, uint8_t isFocused);

    void deHighlightAll();

    void backToPreviousDirectory();

    int16_t getFocusIndex();
    
    uint8_t getFocusType();

    bool isRootDirectory();
};

#endif // MODEL_HPP
