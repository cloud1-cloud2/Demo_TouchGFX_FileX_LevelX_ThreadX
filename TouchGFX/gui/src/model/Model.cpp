#include <cstdint>
#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include "fx_api.h"
#include "stdio.h"

extern "C" {
    extern UINT            status;
    extern FX_MEDIA        media;
    extern CHAR            next_name[FX_MAX_LONG_NAME_LEN];
}

Model::Model() : modelListener(0)
{

}

void Model::tick()
{

}

void Model::updateCurrentPath()
{
    //如果是在根目录
    if (currentPath[0] == '\\' && currentPath[1] == '\0')
    {
        sprintf((char*)currentPath, "%s%s", currentPath, fileNameList[focusIndex]);
        return;
    }

    //根据focusIndex、fileNameList和currentPath更新currentPath
    sprintf((char*)currentPath, "%s\\%s", currentPath, fileNameList[focusIndex]);
}

void Model::updateFileNameList()
{
    uint16_t counter = 0;
    
    status = fx_directory_default_set(&media, (char*)currentPath);
    if (status != FX_SUCCESS)
    {
        while(1);
    }

    status = fx_directory_first_entry_find(&media, next_name);
    if(next_name[0] == '\0') // 如果目录为空
    {
        fileNum = 0;
        return;
    }else {
        sprintf((char*)fileNameList[counter], "%s", next_name);
        counter++;
    }

    if (status == FX_NO_MORE_ENTRIES) 
    {
       ; // 遍历完成
    } else if (status != FX_SUCCESS) 
    {
        while(1);
    }

    while(1) {
        status = fx_directory_next_entry_find(&media, next_name);
        if (status == FX_NO_MORE_ENTRIES) {
            break;  // 遍历完成
        } else if (status != FX_SUCCESS) {
            // 错误处理
            while(1);
        }
        
        // 处理找到的条目
        sprintf((char*)fileNameList[counter], "%s", next_name);
        counter++;
    }

    fileNum = counter;
}

void Model::setFocusIndex(int8_t newIndex)
{
    focusIndex = newIndex;
}

void Model::updateFocusType()
{
    UINT         attributes;
    status = fx_directory_information_get(&media, (CHAR *)fileNameList[focusIndex], &attributes, FX_NULL, 
                                          FX_NULL, FX_NULL, FX_NULL, FX_NULL, FX_NULL, FX_NULL);
    if (status != FX_SUCCESS)
    {
        while(1);
    }

    if (attributes & FX_DIRECTORY)
    {
        focusType = 1; // directory
    }
    else
    {
        focusType = 0; // file
    }
}

uint8_t Model::getFocusType()
{
    return focusType;
}

void Model::updateFocusIndex(int8_t change)
{
    int8_t newIndex = focusIndex + change;
    if (newIndex >= 0 && newIndex < fileNum)
    {
        focusIndex = newIndex;
    }
}

int16_t Model::getFocusIndex()
{
    return focusIndex;
}

void Model::setFocusInfo(uint8_t index, uint8_t isFocused)
{
    focusInfo[index] = isFocused;
}

void Model::deHighlightAll()
{
    for (uint8_t i = 0; i < fileNum; i++)
    {
        focusInfo[i] = 0;
    }
}

void Model::backToPreviousDirectory()
{
    // 如果当前路径是根目录，则不执行任何操作
    if (currentPath[0] == '\\' && currentPath[1] == '\0')
    {
        return;
    }

    // 从currentPath中移除最后一个目录或文件
    int len = strlen((char*)currentPath);
    for (int i = len - 1; i >= 0; i--)
    {
        if (currentPath[i] == '\\')
        {
            currentPath[i] = '\0'; // 截断字符串，移除最后一个目录或文件
            break;
        }
    }

    if (currentPath[0] == '\0') // 如果路径变为空，设置为根目录
    {
        currentPath[0] = '\\';
        currentPath[1] = '\0';
    }
}

bool Model::isRootDirectory()
{
    return (currentPath[0] == '\\' && currentPath[1] == '\0');
}