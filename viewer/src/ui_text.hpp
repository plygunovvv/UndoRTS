#pragma once

// The interface's text lives in undorts_ui (include/undorts/ui/text.hpp);
// the viewer's code uses it under its own namespace.
#include <undorts/ui/text.hpp>

namespace undorts::viewer {

using ui::search_form;
using ui::set_ui_language;
using ui::tr;
using ui::trf;
using ui::ui_language;
using ui::UiLanguage;

} // namespace undorts::viewer
