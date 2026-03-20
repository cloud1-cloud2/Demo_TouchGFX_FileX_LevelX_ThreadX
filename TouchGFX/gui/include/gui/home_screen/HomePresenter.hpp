#ifndef HOMEPRESENTER_HPP
#define HOMEPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <touchgfx/Unicode.hpp>
#include <gui/containers/ScrollListElement.hpp>

using namespace touchgfx;

class HomeView;

class HomePresenter : public touchgfx::Presenter, public ModelListener
{
public:
    HomePresenter(HomeView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~HomePresenter() {}

private:
    HomePresenter();

    HomeView& view;

public:
    void scrollListUpdateItem(ScrollListElement& item, int16_t itemIndex);
    void leftButtonPressed();
    void centerButtonPressed();
    void upButtonPressed();
    void downButtonPressed();
};

#endif // HOMEPRESENTER_HPP
