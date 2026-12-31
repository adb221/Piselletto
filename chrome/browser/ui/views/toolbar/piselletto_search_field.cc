#include "chrome/browser/ui/views/toolbar/piselletto_search_field.h"

#include "base/functional/bind.h"
#include "base/memory/raw_ptr.h"
#include "base/strings/string_util.h"
#include "base/strings/utf_string_conversions.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_change_registrar.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/navigation_controller.h"
#include "content/public/browser/web_contents.h"
#include "net/base/url_util.h"
#include "ui/events/event.h"
#include "ui/events/keycodes/keyboard_codes.h"
#include "ui/views/accessibility/view_accessibility.h"
#include "ui/views/controls/textfield/textfield.h"
#include "ui/views/controls/textfield/textfield_controller.h"
#include "ui/views/layout/flex_layout_types.h"
#include "ui/views/view_class_properties.h"

namespace {

class GoogleSearchField : public views::Textfield,
                          public views::TextfieldController {
 public:
  explicit GoogleSearchField(BrowserWindowInterface* browser)
      : browser_(browser) {
    set_controller(this);
    SetPlaceholderText(u"Google");
    GetViewAccessibility().SetName(u"Google");
    SetDefaultWidthInChars(16);
    SetMinimumWidthInChars(6);
    SetProperty(
        views::kFlexBehaviorKey,
        views::FlexSpecification(views::MinimumFlexSizeRule::kScaleToMinimum,
                                 views::MaximumFlexSizeRule::kPreferred));
    Profile* profile = browser_->GetProfile();
    if (profile->IsOffTheRecord() || profile->IsGuestSession()) {
      return;
    }
    changes_.Init(profile->GetPrefs());
    changes_.Add(prefs::kPisellettoGoogleDraft,
                 base::BindRepeating(&GoogleSearchField::RestoreDraft,
                                     base::Unretained(this)));
    RestoreDraft();
  }

  ~GoogleSearchField() override { set_controller(nullptr); }

 private:
  void RestoreDraft() {
    const auto draft =
        base::UTF8ToUTF16(browser_->GetProfile()->GetPrefs()->GetString(
            prefs::kPisellettoGoogleDraft));
    if (GetText() != draft) {
      SetText(draft);
    }
  }

  void ContentsChanged(views::Textfield*, const std::u16string& text) override {
    if (changes_.IsObserved(prefs::kPisellettoGoogleDraft)) {
      browser_->GetProfile()->GetPrefs()->SetString(
          prefs::kPisellettoGoogleDraft, base::UTF16ToUTF8(text));
    }
  }

  bool HandleKeyEvent(views::Textfield*, const ui::KeyEvent& event) override {
    if (event.type() != ui::EventType::kKeyPressed ||
        event.key_code() != ui::VKEY_RETURN || IsIMEComposing()) {
      return false;
    }
    auto query = base::TrimWhitespace(GetText(), base::TRIM_ALL);
    auto* tab = browser_->GetTabStripModel()->GetActiveWebContents();
    if (tab && !query.empty()) {
      content::NavigationController::LoadURLParams params(
          net::AppendQueryParameter(GURL("https://www.google.com/search"), "q",
                                    base::UTF16ToUTF8(query)));
      params.transition_type = ui::PAGE_TRANSITION_TYPED;
      tab->GetController().LoadURLWithParams(params);
      tab->Focus();
    }
    return true;
  }

  const raw_ptr<BrowserWindowInterface> browser_;
  PrefChangeRegistrar changes_;
};

}  // namespace

std::unique_ptr<views::View> CreatePisellettoSearchField(
    BrowserWindowInterface* browser) {
  return std::make_unique<GoogleSearchField>(browser);
}
