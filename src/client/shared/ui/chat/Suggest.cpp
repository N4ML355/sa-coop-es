#include "shared/ui/chat/Suggest.h"

#include <algorithm>
#include <cwchar>
#include <string>
#include <vector>

#include "shared/api/net-session/Session.h"
#include "shared/config/Config.h"
#include "shared/ui/renderer/Renderer.h"

namespace coop::ui {

namespace {

struct CommandInfo {
    const wchar_t* name;   // "/cmd"
    const wchar_t* args;   // argument hint, may be empty
    const wchar_t* info;   // what it does
    bool takesArgs;        // a space is added after the completion when it takes arguments
};

// Every command the mod understands: the client's own (Core.cpp's HandleChatSubmit), the modules' OnCommand
// (/blip, /tp, /tphere) and the server's (HandleCommand: it sends its answers in both languages).
constexpr CommandInfo COMMANDS[] = {
    {L"/help", L"", L"lista de comandos", false},
    {L"/players", L"", L"jugadores, ping y estado", false},
    {L"/pm", L"<id> <texto>", L"mensaje privado", true},
    {L"/me", L"<acción>", L"mostrar una acción en el chat", true},
    {L"/tp", L"[jugador]", L"ir hacia ese jugador; sin argumento, hacia el anfitrión", true},
    {L"/tphere", L"[jugador]", L"traer a ese jugador hacia ti", true},
    {L"/kick", L"<nick o nº> [motivo]", L"expulsar a un jugador (anfitrión)", true},
    {L"/say", L"<texto>", L"decir algo como servidor (anfitrión)", true},
    {L"/blip", L"[color]", L"color de tu marca en el radar del otro (default para quitarla)", true},
    {L"/anims", L"[número]", L"ventana de animaciones o la animación de ese número", true},
    {L"/voice", L"", L"activar o apagar el micrófono", false},
    {L"/save", L"", L"guardar tu personaje en el servidor", false},
    {L"/skin", L"", L"guardar tu ropa en el servidor", false},
    {L"/disconnect", L"", L"salir de la sesión", false},
    {L"/quitcoop", L"", L"salir de la sesión (igual que /disconnect)", false},
    {L"/coop", L"", L"abrir la ventana de SA:COOP (F9)", false},
    {L"/menu", L"", L"abrir la ventana de SA:COOP (igual que /coop)", false},
    {L"/debug", L"", L"mostrar u ocultar la capa de depuración", false},
};

constexpr uint32_t COLOR_CMD = 0xFFFFD24A;    // the command itself, warm yellow like CoopAndreas'
constexpr uint32_t COLOR_ARGS = 0xFF969696;   // the argument hint
constexpr uint32_t COLOR_INFO = 0xFFC8C8C8;   // the description
constexpr uint32_t COLOR_HINT = 0xFF8C8C8C;   // the footer, the "no such command" line
constexpr uint32_t COLOR_SELBG = 0xC8465AA0;  // the selected row's background
constexpr int kMaxVisibleRows = 8;

std::wstring Lower(std::wstring text) {
    std::transform(text.begin(), text.end(), text.begin(), [](wchar_t c) {
        if (c >= L'A' && c <= L'Z') return (wchar_t)(c + 32);
        if (c >= 0x410 && c <= 0x42F) return (wchar_t)(c + 0x20);  // Cyrillic capitals, just in case
        return c;
    });
    return text;
}

// A drawn run of characters with one colour.
struct Segment {
    std::wstring text;
    uint32_t color;
};

struct Item {
    std::wstring completion;    // what Tab puts into the input
    std::vector<Segment> display;
};

std::vector<Item> g_items;
int g_selected = -1;
int g_scroll = 0;
std::wstring g_emptyHint;

void ResetItems() {
    g_items.clear();
    g_selected = -1;
    g_scroll = 0;
    g_emptyHint.clear();
}

void Apply(std::wstring& input, size_t& cursor) {
    input = g_items[g_selected].completion;
    cursor = input.size();
    // a single command was completed ("/tp" -> "/tp "): offer its arguments right away
    if (g_items.size() == 1 && !input.empty() && input.back() == L' ') Suggest::Update(input);
}

}  // namespace

void Suggest::Update(const std::wstring& input) {
    ResetItems();

    if (input.empty() || input[0] != L'/') return;

    const size_t space = input.find(L' ');
    const std::wstring cmd = Lower(input.substr(0, space));

    // still typing the command itself: every command whose name starts with it
    if (space == std::wstring::npos) {
        for (const auto& c : COMMANDS) {
            if (wcsncmp(c.name, cmd.c_str(), cmd.size()) != 0) continue;
            Item item;
            item.completion = std::wstring(c.name) + (c.takesArgs ? L" " : L"");
            item.display.push_back({c.name, COLOR_CMD});
            if (*c.args) item.display.push_back({std::wstring(L" ") + c.args, COLOR_ARGS});
            item.display.push_back({std::wstring(L"  - ") + c.info, COLOR_INFO});
            g_items.push_back(std::move(item));
        }
        if (g_items.empty())
            g_emptyHint = TR(L"no existe ese comando, /help - lista de comandos",
                             L"no such command, /help - the list of commands");
        return;
    }

    // the arguments of /tp and /tphere: the players in the game, as the F2 window shows them
    if (cmd == L"/tp" || cmd == L"/tphere") {
        const std::wstring query = Lower(input.substr(space + 1));
        for (auto& [id, p] : Net().Peers()) {
            const std::wstring name = Lower(Widen(p.name));
            if (!query.empty() && name.compare(0, query.size(), query) != 0 &&
                std::to_wstring(id).compare(0, query.size(), query) != 0)
                continue;
            Item item;
            item.completion = std::wstring(cmd) + L" " + std::to_wstring(id);
            item.display.push_back({std::to_wstring(id), COLOR_CMD});
            item.display.push_back({L"  " + Widen(p.name), COLOR_INFO});
            g_items.push_back(std::move(item));
        }
    }
}

void Suggest::Reset() { ResetItems(); }

bool Suggest::Cycle(bool forward, std::wstring& input, size_t& cursor) {
    if (g_items.empty()) return false;
    const int count = (int)g_items.size();
    g_selected = g_selected < 0 ? (forward ? 0 : count - 1)
                                : (g_selected + (forward ? 1 : count - 1)) % count;
    Apply(input, cursor);
    return true;
}

bool Suggest::Move(int delta, std::wstring& input, size_t& cursor) {
    if (g_items.empty() || g_selected < 0) return false;
    const int count = (int)g_items.size();
    g_selected = (g_selected + delta % count + count) % count;
    Apply(input, cursor);
    return true;
}

void Suggest::Draw(float x, float y, float width) {
    if (g_items.empty() && g_emptyHint.empty()) return;
    auto& g = Gfx();
    if (!g.Ready()) return;
    const float s = g.Scale();
    const float lh = g.LineHeight(FONT_SMALL) * 0.95f;

    struct Row {
        std::vector<Segment> segments;
        bool selected;
    };
    std::vector<Row> rows;

    const int count = (int)g_items.size();
    if (g_selected >= 0) {  // keep the selection in view
        if (g_selected < g_scroll) g_scroll = g_selected;
        if (g_selected >= g_scroll + kMaxVisibleRows) g_scroll = g_selected - kMaxVisibleRows + 1;
    }
    g_scroll = std::clamp(g_scroll, 0, std::max(0, count - kMaxVisibleRows));

    // one hint line (footer, scroll counts, the "no such command" note)
    const auto hintRow = [](const std::wstring& text) { return Row{{Segment{text, COLOR_HINT}}, false}; };
    if (count == 0) {
        rows.push_back(hintRow(g_emptyHint));
    } else {
        if (g_scroll > 0)
            rows.push_back(hintRow(L"... " + std::to_wstring(g_scroll) + L" " +
                                   TR(L"más arriba", L"more above")));
        const int last = std::min(count, g_scroll + kMaxVisibleRows);
        for (int i = g_scroll; i < last; ++i) rows.push_back({g_items[i].display, i == g_selected});
        if (last < count)
            rows.push_back(hintRow(L"... " + std::to_wstring(count - last) + L" " +
                                   TR(L"más abajo", L"more below")));
        rows.push_back(hintRow(TR(L"Tab - completar, Shift+Tab - atrás, flechas - navegar, Enter - ejecutar",
                                  L"Tab - complete, Shift+Tab - back, arrows - browse, Enter - run")));
    }

    // the panel spans the input box's width; the screen's right edge cuts it
    float widest = 0;
    for (auto& row : rows) {
        float w = 0;
        for (auto& seg : row.segments) w += g.TextWidthW(FONT_SMALL, seg.text);
        widest = std::max(widest, w);
    }
    const float panelW = std::max(width, std::min(widest + 16 * s, g.Width() - x - 8 * s));
    const float top = y - 2 * s;
    const float bottom = y + (float)rows.size() * lh + 4 * s;
    g.Rect(x - 8 * s, top, panelW + 16 * s, bottom - top, 0xB0101010);

    float rowY = y;
    for (auto& row : rows) {
        if (row.selected) g.Rect(x - 8 * s, rowY - s, panelW + 16 * s, lh, COLOR_SELBG);
        float rx = x;
        for (auto& seg : row.segments) {
            g.TextW(FONT_SMALL, rx, rowY, seg.text, seg.color, TEXT_SHADOW);
            rx += g.TextWidthW(FONT_SMALL, seg.text);
        }
        rowY += lh;
    }
}

}  // namespace coop::ui
