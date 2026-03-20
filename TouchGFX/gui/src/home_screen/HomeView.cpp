#include "touchgfx/Unicode.hpp"
#include "touchgfx/containers/ListLayout.hpp"
#include "touchgfx/containers/ScrollableContainer.hpp"
#include "touchgfx/widgets/TextArea.hpp"
#include "touchgfx/widgets/TextAreaWithWildcard.hpp"
#include <gui/home_screen/HomeView.hpp>
#include <gui/containers/ScrollListElement.hpp>
#include <touchgfx/Color.hpp>
#include <texts/TextKeysAndLanguages.hpp>
#include <touchgfx/Utils.hpp>

HomeView::HomeView()
{
    
}

void HomeView::setupScreen()
{
    HomeViewBase::setupScreen();
}

void HomeView::tearDownScreen()
{
    HomeViewBase::tearDownScreen();
}

void HomeView::scrollListUpdateItem(ScrollListElement& item, int16_t itemIndex)
{
    presenter -> scrollListUpdateItem(item, itemIndex);
}

void HomeView::leftButtonPressed()
{
    presenter -> leftButtonPressed();
}

void HomeView::centerButtonPressed()
{
    presenter -> centerButtonPressed();
}

void HomeView::upButtonPressed()
{
    presenter -> upButtonPressed();
}

void HomeView::downButtonPressed()
{
    presenter -> downButtonPressed();
}