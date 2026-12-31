#ifndef CHROME_BROWSER_UI_VIEWS_TOOLBAR_PISELLETTO_SEARCH_FIELD_H_
#define CHROME_BROWSER_UI_VIEWS_TOOLBAR_PISELLETTO_SEARCH_FIELD_H_

#include <memory>

class BrowserWindowInterface;
namespace views {
class View;
}

std::unique_ptr<views::View> CreatePisellettoSearchField(
    BrowserWindowInterface* browser);

#endif  // CHROME_BROWSER_UI_VIEWS_TOOLBAR_PISELLETTO_SEARCH_FIELD_H_
