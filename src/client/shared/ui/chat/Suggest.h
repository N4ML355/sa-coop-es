#pragma once
#include <string>

namespace coop::ui {

// Minecraft-like command completion for the chat input: while a "/" command is typed a list of the matching
// commands (with short hints) is shown under the input, Tab / Shift+Tab put the next or the previous one into
// the input, and the up/down arrows browse the list once Tab was used.
class Suggest {
public:
    // recomputes the list from what is typed, the selection starts over
    static void Update(const std::wstring& input);
    static void Reset();

    // Tab (forward) / Shift+Tab: puts the selected command into the input, false when there is nothing to complete
    static bool Cycle(bool forward, std::wstring& input, size_t& cursor);

    // up/down arrows, only while a suggestion is selected (otherwise the arrows browse the chat history)
    static bool Move(int delta, std::wstring& input, size_t& cursor);

    // the list under the input box: x, y = its top left, width = the panel's width (the input box's own)
    static void Draw(float x, float y, float width);
};

}  // namespace coop::ui
