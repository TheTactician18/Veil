#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>

int main() {
  using namespace ftxui;

  Element title = text("FTXUI Dashboard") | bold | center;
  Element left_panel = text("Left Panel") | border;
  Element right_panel = vbox({
                            text("Main Content Area") | flex,
                            separator(),
                            text("Status: Ready") | dim,
                        })
                        | border
                        | flex;

  Element document = vbox({
      title,
      separator(),
      hbox({left_panel, right_panel}) | flex,
  });

  auto screen = Screen::Create(Dimension::Full(), Dimension::Fit(document));
  Render(screen, document);
  screen.Print();
}