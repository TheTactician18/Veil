#include <iostream>
#include <string>
#include <vector>

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

using namespace std;
using namespace ftxui;

namespace {

enum class Page { Dashboard, Contacts, Chat, Profile, Settings };
enum class Theme { Classic, Tech, Neo };

// BACKEND INTEGRATION POINT:
// Объявления интерфейсов будущих модулей можно подключить здесь
// через отдельные заголовки. Саму бизнес-логику держать вне TUI.

struct Palette {
  Color accent;
  Color accent_soft;
  Color text;
  Color muted;
  Color panel;
  Color border;
  Color success;
};

Palette GetPalette(Theme theme) {
  switch (theme) {
    case Theme::Tech:
      return {Color::RGB(40, 170, 255), Color::RGB(10, 55, 100),
              Color::RGB(225, 242, 255), Color::RGB(110, 160, 195),
              Color::RGB(5, 18, 31), Color::RGB(20, 110, 175),
              Color::RGB(60, 220, 145)};
    case Theme::Neo:
      return {Color::RGB(80, 155, 255), Color::RGB(20, 55, 105),
              Color::RGB(238, 242, 250), Color::RGB(145, 160, 185),
              Color::RGB(13, 19, 31), Color::RGB(65, 105, 165),
              Color::RGB(80, 210, 145)};
    case Theme::Classic:
    default:
      return {Color::RGB(45, 135, 255), Color::RGB(15, 48, 92),
              Color::RGB(235, 240, 248), Color::RGB(135, 150, 175),
              Color::RGB(12, 17, 27), Color::RGB(45, 75, 115),
              Color::RGB(65, 205, 135)};
  }
}

string ThemeName(Theme theme) {
  switch (theme) {
    case Theme::Tech: return "Tech Terminal";
    case Theme::Neo: return "Neo Classic";
    default: return "Classic Minimal";
  }
}

string PageName(Page page) {
  switch (page) {
    case Page::Contacts: return "КОНТАКТЫ";
    case Page::Chat: return "ЛИЧНЫЙ ЧАТ";
    case Page::Profile: return "ПРОФИЛЬ";
    case Page::Settings: return "НАСТРОЙКИ";
    default: return "ОБЗОР";
  }
}

Element VMark(const Palette& p) {
  return vbox({
      text(" \\      / ") | color(p.accent) | bold,
      text("  \\    /  ") | color(p.accent) | bold,
      text("   \\  /   ") | color(p.accent) | bold,
      text("    \\/    ") | color(p.accent) | bold,
  });
}

Element Panel(string title, Elements body, const Palette& p) {
  Elements content;
  content.push_back(text(" " + title + " ") | color(p.accent) | bold);
  content.push_back(separator() | color(p.border));
  for (auto& item : body) content.push_back(item);
  return vbox(content) | border | color(p.border) |
         bgcolor(p.panel) | flex;
}

} 

int main() {
  auto screen = ScreenInteractive::Fullscreen();

  Page page = Page::Dashboard;
  Theme theme = Theme::Classic;

  auto root = Renderer([&] {

    const Palette p = GetPalette(theme);

    auto nav_item = [&](string label, Page target) -> Element {
      const bool active = page == target;
      auto item = text(string(active ? " > " : "   ") + label);
      return active ? (item | color(p.accent) | bold | bgcolor(p.accent_soft))
                    : (item | color(p.muted));
    };

    auto header = hbox({
        VMark(p),
        separator() | color(p.border),
        vbox({
            text("VEIL") | bold | color(p.text),
            text("TUI MESSENGER  /  C++20") | color(p.muted),
        }) | center,
        filler(),
        text("   " + ThemeName(theme)) | color(p.muted),
    }) | border | color(p.border) | bgcolor(p.panel);

    auto sidebar = Panel("НАВИГАЦИЯ", {
        nav_item("01  Обзор", Page::Dashboard),
        nav_item("02  Контакты", Page::Contacts),
        nav_item("03  Чат", Page::Chat),
        nav_item("04  Профиль", Page::Profile),
        nav_item("05  Настройки", Page::Settings),
        separator() | color(p.border),
        text("F1-F5  Перейти") | color(p.muted),
        text("F6     Сменить тему") | color(p.muted),
        text("ESC    На главную") | color(p.muted),
        text("Ctrl+C Выход") | color(p.muted),
    }, p) | size(WIDTH, EQUAL, 27);

    Element content;

    if (page == Page::Dashboard) {
      // DASHBOARD: место для UI-компонентов обзора.
      // Данные для них получать из отдельного сервиса/модуля приложения.
      content = vbox({
          text("VEIL") | bold | color(p.text) | center,
          VMark(p) | center,
          text("TUI INTERFACE") | color(p.muted) | center,
          filler(),
      }) | flex;
    } else if (page == Page::Contacts) {
      // CONTACTS UI:
      // 1. Здесь разместить компонент списка контактов.
      // 2. Получать список через ContactsService (реализовать отдельно).
      // 3. Обработчик выбора контакта должен обновлять выбранный контакт.
      content = Panel("КОНТАКТЫ", {}, p) | flex;
    } else if (page == Page::Chat) {
      // CHAT UI:
      // 1. Здесь разместить компонент истории сообщений.
      // 2. Здесь разместить поле ввода и кнопку/событие отправки.
      // 3. Историю загружать через MessageService/StorageService.
      // 4. Отправку передавать в MessageService; сеть и шифрование — не здесь.
      content = Panel("ЧАТ", {}, p) | flex;
    } else if (page == Page::Profile) {
      // PROFILE UI:
      // Здесь разместить поля профиля и действия редактирования.
      // Загрузку/сохранение профиля выполнять через отдельный ProfileService.
      content = Panel("ПРОФИЛЬ", {}, p) | flex;
    } else {
      // SETTINGS UI:
      // Здесь добавлять элементы настроек. Сохранение параметров
      // подключить к отдельному SettingsService/конфигурационному файлу.
      content = vbox({
          Panel("ВНЕШНИЙ ВИД", {
              text("Текущая тема: " + ThemeName(theme)) | color(p.accent),
              text("F6 — переключить тему") | color(p.muted),
              text("Classic Minimal  /  Tech Terminal  /  Neo Classic") |
                  color(p.muted),
          }, p),
          filler(),
      }) | flex;
    }

    auto main_area = vbox({
        hbox({
            text(" / " + PageName(page) + " ") | color(p.accent) | bold,
            filler(),
        }),
        content | flex,
        separator() | color(p.border),
        text("Veil TUI  •  C++20  •  FTXUI  •  Prototype build") |
            color(p.muted),
    }) | flex | border | color(p.border);

    return vbox({
        header,
        hbox({sidebar, main_area}) | flex,
        text("  F1-F5: navigation   F6: theme   ESC: dashboard   Ctrl+C: quit") |
            color(p.muted),
    }) | bgcolor(Color::RGB(5, 8, 14)) | flex;
  });

  root |= CatchEvent([&](Event event) {
    // INPUT / ACTION HANDLERS:
    // Новые сочетания клавиш и UI-события подключать здесь.
    // Обработчик должен вызывать метод соответствующего сервиса,
    // а не содержать внутри сетевую, криптографическую или DB-логику.
    if (event == Event::CtrlC) {
      screen.ExitLoopClosure()();
      return true;
    }
    if (event == Event::Escape) {
      page = Page::Dashboard;
      return true;
    }
    if (event == Event::F1) { page = Page::Dashboard; return true; }
    if (event == Event::F2) { page = Page::Contacts; return true; }
    if (event == Event::F3) { page = Page::Chat; return true; }
    if (event == Event::F4) { page = Page::Profile; return true; }
    if (event == Event::F5) { page = Page::Settings; return true; }
    if (event == Event::F6) {
      theme = static_cast<Theme>((static_cast<int>(theme) + 1) % 3);
      // TODO (если понадобится): сохранять выбранную тему в настройках.
      return true;
    }

    // TODO: добавлять обработчики событий экранов выше этого return false.
    return false;
  });

  screen.Loop(root);
  return 0;
}