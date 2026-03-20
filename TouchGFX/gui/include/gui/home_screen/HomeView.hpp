#ifndef HOMEVIEW_HPP
#define HOMEVIEW_HPP

#include <cstdint>
#include <gui_generated/home_screen/HomeViewBase.hpp>
#include <gui/home_screen/HomePresenter.hpp>

class HomeView : public HomeViewBase
{
public:
    HomeView();
    virtual ~HomeView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

protected:

private:

public:
    virtual void scrollListUpdateItem(ScrollListElement& item, int16_t itemIndex);

    virtual void leftButtonPressed();

    virtual void centerButtonPressed();

    virtual void upButtonPressed();

    virtual void downButtonPressed();

    void setScrollListItemNum(uint16_t num)
    {
        scrollList.setNumberOfItems(num);
    }

    uint16_t getScrollListItemNum()
    {
        return scrollList.getNumberOfItems();
    }

    void invalidateScrollList()
    {
        scrollList.invalidate();
    }

    void updatePath(int8_t *path)
    {
        touchgfx::Unicode::fromUTF8((const uint8_t*)path, pathTextAreaBuffer, 50);
        pathTextArea.invalidate();
    }
    
    void updateScrollListItem(uint16_t index)
    {
        scrollList.itemChanged(index);
    }
};

#endif // HOMEVIEW_HPP
