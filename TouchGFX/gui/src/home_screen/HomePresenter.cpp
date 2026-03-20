#include "touchgfx/Unicode.hpp"
#include "touchgfx/containers/scrollers/ScrollList.hpp"
#include <gui/home_screen/HomeView.hpp>
#include <gui/home_screen/HomePresenter.hpp>

HomePresenter::HomePresenter(HomeView& v)
    : view(v)
{

}

void HomePresenter::activate()
{
    model->updateFileNameList();
    model->setFocusIndex(0); // 设置初始焦点为第一个文件
    model->setFocusInfo(0, 1); // 设置第一个文件为高亮
    view.setScrollListItemNum(model->fileNum);
    view.invalidateScrollList();
}

void HomePresenter::deactivate()
{

}

void HomePresenter::scrollListUpdateItem(ScrollListElement& item, int16_t itemIndex)
{
    touchgfx::Unicode::UnicodeChar fileNameUnicode[21];
    touchgfx::Unicode::fromUTF8((const uint8_t*)model->fileNameList[itemIndex], fileNameUnicode, 21);
    item.setText(fileNameUnicode);
    item.setHighlight(model->focusInfo[itemIndex]);
}

void HomePresenter::leftButtonPressed()
{
    if(model->isRootDirectory())
    {
        return; // 如果已经在根目录，左键不执行任何操作
    }

    // 返回上一级目录的逻辑
    model->backToPreviousDirectory();
    model->updateFileNameList();
    view.updatePath(model->currentPath);
    model->setFocusIndex(0); // 设置焦点为第一个文件
    model->deHighlightAll();
    model->setFocusInfo(0, 1); // 设置第一个文件为高亮
    view.setScrollListItemNum(model->fileNum);
    view.invalidateScrollList();
}

void HomePresenter::centerButtonPressed()
{
    model->updateFocusType();

    if (model->getFocusType() == 1) // directory
    {
        model->updateCurrentPath();

        model->updateFileNameList();

        view.updatePath(model->currentPath);
        model->setFocusIndex(0); // 设置焦点为第一个文件
        model->deHighlightAll();
        model->setFocusInfo(0, 1); // 设置第一个文件为高亮
        
        view.setScrollListItemNum(model->fileNum);
        view.invalidateScrollList();
    }
}

void HomePresenter::upButtonPressed()
{
    model->setFocusInfo(model->getFocusIndex(), 0); // 取消上一个焦点的高亮
    view.updateScrollListItem(model->getFocusIndex());

    model->updateFocusIndex(-1);

    model->setFocusInfo(model->getFocusIndex(), 1); // 设置新焦点的高亮
    view.updateScrollListItem(model->getFocusIndex());
}

void HomePresenter::downButtonPressed()
{
    model->setFocusInfo(model->getFocusIndex(), 0); // 取消上一个焦点的高亮
    view.updateScrollListItem(model->getFocusIndex());

    model->updateFocusIndex(1);

    model->setFocusInfo(model->getFocusIndex(), 1); // 设置新焦点的高亮
    view.updateScrollListItem(model->getFocusIndex());
}