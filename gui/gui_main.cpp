#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <windowsx.h>

#include "../BoardGame_Framework.h"
#include "../XO_Game.h"
#include "../MemoryXO_Game.h"
#include "../Numerical_Board.h"
#include "../MisereTicTacToe.h"
#include "../DiamondTicTacToe.h"
#include "../SUS_GAME.h"
#include "../FourInARow.h"
#include "../TicTacToe4x4.h"
#include "../SmartAI4x4.h"
#include "../PyramidTicTacToe.h"
#include "../SmartAIPyramid.h"
#include "../TicTacToe5x5.h"
#include "../WordTicTacToe.h"
#include "../SmartAIFactory.h"

#include <algorithm>
#include <functional>
#include <memory>
#include <string>
#include <vector>

enum class Kind { XO, MEMORY, NUMERICAL, MISERE, DIAMOND, SUS, FOUR, FOURBYFOUR, PYRAMID, FIVE, WORD };

struct GameInfo {
    Kind kind;
    const wchar_t* name;
    const wchar_t* rules;
};

static const GameInfo GAMES[] = {
    { Kind::XO, L"Classic X-O", L"Get three in a row." },
    { Kind::MEMORY, L"Memory X-O", L"Three in a row wins, but the marks stay hidden until the end." },
    { Kind::NUMERICAL, L"Numerical", L"P1 plays odd, P2 plays even. Fill a line that sums to 15. Pick a number, then a cell." },
    { Kind::MISERE, L"Misere X-O", L"Whoever makes three in a row LOSES." },
    { Kind::DIAMOND, L"Diamond", L"Win with a line of 3 and a line of 4 in different directions." },
    { Kind::SUS, L"SUS", L"P1 places S, P2 places U. Most S-U-S lines when the board is full wins." },
    { Kind::FOUR, L"Four in a Row", L"Click a column to drop a disc. Connect four." },
    { Kind::FOURBYFOUR, L"4x4 Moving", L"Click your piece, then an adjacent empty cell. Three in a row wins." },
    { Kind::PYRAMID, L"Pyramid", L"Three in a row on the pyramid." },
    { Kind::FIVE, L"5x5", L"After 24 moves, the player with more three-in-a-rows wins." },
    { Kind::WORD, L"Word X-O", L"Click a cell, then pick a letter. Form a word from dic.txt to win." },
};

static bgf::PlayerType g_types[2] = { bgf::PlayerType::HUMAN, bgf::PlayerType::AI };
static const char* PLAYER_NAMES[2] = { "Player 1", "Player 2" };

struct Session {
    virtual ~Session() = default;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual std::wstring cell(int r, int c) const = 0;
    virtual bool play(int r, int c, int value, int fr, int fc) = 0;
    virtual bool step_ai() = 0;
    virtual bool over() const = 0;
    virtual std::wstring message() const = 0;
    virtual int turn() const = 0;
    virtual int symbol() const = 0;
};

template <typename T>
struct TypedSession : Session {
    std::shared_ptr<bgf::Board<T>> board;
    std::array<std::shared_ptr<bgf::Player<T>>, 2> players;
    std::unique_ptr<bgf::GameEngine<T>> engine;
    int moves = 0;

    TypedSession(std::shared_ptr<bgf::Board<T>> b, std::array<std::shared_ptr<bgf::Player<T>>, 2> p)
        : board(b), players(p), engine(std::make_unique<bgf::GameEngine<T>>(b, p)) {}

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    std::wstring cell(int r, int c) const override {
        auto view = over() ? board->get_board_matrix() : board->get_display_matrix();
        T v = view[r][c];
        if constexpr (std::is_same_v<T, int>) return v == 0 ? L"" : std::to_wstring(v);
        else {
            if (v == ' ' || v == '.') return L"";
            return std::wstring(1, static_cast<wchar_t>(v));
        }
    }

    bool play(int r, int c, int value, int fr, int fc) override {
        if (over() || players[turn()]->get_type() != bgf::PlayerType::HUMAN) return false;
        T s = static_cast<T>(value);
        bool ok = fr >= 0 ? engine->submit_move(bgf::Move<T>(r, c, s, fr, fc))
                          : engine->submit_move(bgf::Move<T>(r, c, s));
        if (ok) ++moves;
        return ok;
    }

    bool step_ai() override {
        bool ok = engine->step_ai();
        if (ok) ++moves;
        return ok;
    }

    bool stuck() const {
        if (moves >= 300) return true;
        T s = players[turn()]->get_symbol();
        return board->get_valid_moves(s).empty();
    }

    bool over() const override {
        return engine->get_status() != bgf::GameStatus::IN_PROGRESS || stuck();
    }

    std::wstring message() const override {
        if (engine->get_status() == bgf::GameStatus::IN_PROGRESS)
            return moves >= 300 ? L"Draw (move limit reached)" : L"Draw (no moves left)";
        std::string m = engine->get_status_message();
        return std::wstring(m.begin(), m.end());
    }

    int turn() const override {
        return &engine->get_current_player() == players[0].get() ? 0 : 1;
    }

    int symbol() const override { return static_cast<int>(players[turn()]->get_symbol()); }
};

template <typename T, typename B, typename F>
std::unique_ptr<Session> make_session(T s0, T s1, F smart_player) {
    T symbols[2] = { s0, s1 };
    std::array<std::shared_ptr<bgf::Player<T>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        if (g_types[i] == bgf::PlayerType::AI)
            players[i] = smart_player(PLAYER_NAMES[i], symbols[i]);
        else if (g_types[i] == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<T>>(PLAYER_NAMES[i], symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<T>>(PLAYER_NAMES[i], symbols[i], bgf::PlayerType::HUMAN);
    }
    return std::make_unique<TypedSession<T>>(std::make_shared<B>(), players);
}

template <typename P>
auto make_player() {
    return [](const char* n, char s) -> std::shared_ptr<bgf::Player<char>> { return std::make_shared<P>(n, s); };
}

std::unique_ptr<Session> new_session(Kind k) {
    switch (k) {
    case Kind::XO: return make_session<char, XOBoard>('X', 'O', make_player<XOMinimaxPlayer>());
    case Kind::MEMORY: return make_session<char, MemoryXOBoard>('X', 'O', make_player<XOMinimaxPlayer>());
    case Kind::NUMERICAL: return make_session<int, Numerical_Board>(0, 0, [](const char* n, int) { return smart::numerical(n); });
    case Kind::MISERE: return make_session<char, MisereBoard>('X', 'O', make_player<MisereAIPlayer>());
    case Kind::DIAMOND: return make_session<char, DiamondBoard>('X', 'O', make_player<DiamondAIPlayer>());
    case Kind::SUS: return make_session<char, SUSBoard>('S', 'U', [](const char* n, char s) { return smart::sus(n, s); });
    case Kind::FOUR: return make_session<char, FourInARowBoard>('X', 'O', [](const char* n, char s) { return smart::four_in_a_row(n, s); });
    case Kind::FOURBYFOUR: return make_session<char, TicTacToe4x4>('X', 'O', make_player<SmartAI4x4>());
    case Kind::PYRAMID: return make_session<char, PyramidTicTacToe>('X', 'O', make_player<SmartAIPyramid>());
    case Kind::FIVE: return make_session<char, Board5x5>('X', 'O', [](const char* n, char s) { return smart::five_by_five(n, s); });
    case Kind::WORD: return make_session<char, WordBoard>('1', '2', [](const char* n, char s) { return smart::word(n, s); });
    }
    return nullptr;
}

enum class Screen { MENU, SETUP, GAME };

struct Button {
    RECT rect;
    std::function<void()> action;
};

static const int W = 1000, H = 760;
static Screen g_screen = Screen::MENU;
static int g_game = 0;
static std::unique_ptr<Session> g_session;
static std::vector<Button> g_buttons;
static int g_from_r = -1, g_from_c = -1, g_sel_r = -1, g_sel_c = -1, g_number = 0;
static HWND g_hwnd;
static HDC g_dc;

const COLORREF BG = RGB(15, 17, 26), PANEL = RGB(28, 32, 48), PANEL2 = RGB(39, 45, 66),
    TEXT = RGB(232, 236, 245), MUTED = RGB(145, 154, 178), ACCENT = RGB(99, 102, 241),
    P1 = RGB(244, 87, 108), P2 = RGB(56, 189, 248), GOLD = RGB(250, 204, 21);

void box(RECT r, COLORREF fill, int radius = 16) {
    HBRUSH b = CreateSolidBrush(fill);
    HPEN p = CreatePen(PS_SOLID, 1, fill);
    HGDIOBJ ob = SelectObject(g_dc, b), op = SelectObject(g_dc, p);
    RoundRect(g_dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(g_dc, ob);
    SelectObject(g_dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

void disc(RECT r, COLORREF fill) {
    HBRUSH b = CreateSolidBrush(fill);
    HGDIOBJ ob = SelectObject(g_dc, b), op = SelectObject(g_dc, GetStockObject(NULL_PEN));
    Ellipse(g_dc, r.left, r.top, r.right, r.bottom);
    SelectObject(g_dc, ob);
    SelectObject(g_dc, op);
    DeleteObject(b);
}

void text(RECT r, const std::wstring& s, int size, COLORREF color, bool bold = false) {
    HFONT f = CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
        0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
    HGDIOBJ of = SelectObject(g_dc, f);
    SetTextColor(g_dc, color);
    SetBkMode(g_dc, TRANSPARENT);
    DrawTextW(g_dc, s.c_str(), -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(g_dc, of);
    DeleteObject(f);
}

void button(RECT r, const std::wstring& label, COLORREF fill, std::function<void()> action, int size = 20) {
    box(r, fill);
    text(r, label, size, TEXT, true);
    g_buttons.push_back({ r, std::move(action) });
}

void clear_selection() {
    g_from_r = g_from_c = g_sel_r = g_sel_c = -1;
    g_number = 0;
}

void schedule_ai() {
    KillTimer(g_hwnd, 1);
    if (g_screen == Screen::GAME && g_session && !g_session->over() &&
        g_types[g_session->turn()] != bgf::PlayerType::HUMAN)
        SetTimer(g_hwnd, 1, 550, nullptr);
}

void start_game() {
    g_session = new_session(GAMES[g_game].kind);
    g_screen = Screen::GAME;
    clear_selection();
    schedule_ai();
}

void after_move(bool ok) {
    if (ok) {
        clear_selection();
        schedule_ai();
    }
}

void click_cell(int r, int c) {
    Session& s = *g_session;
    if (s.over() || g_types[s.turn()] != bgf::PlayerType::HUMAN) return;
    Kind k = GAMES[g_game].kind;
    if (k == Kind::FOURBYFOUR) {
        std::wstring mine(1, static_cast<wchar_t>(s.symbol()));
        if (s.cell(r, c) == mine) { g_from_r = r; g_from_c = c; }
        else if (g_from_r >= 0) after_move(s.play(r, c, s.symbol(), g_from_r, g_from_c));
    }
    else if (k == Kind::WORD) {
        if (s.cell(r, c).empty()) { g_sel_r = r; g_sel_c = c; }
    }
    else if (k == Kind::NUMERICAL) {
        if (g_number) after_move(s.play(r, c, g_number, -1, -1));
    }
    else after_move(s.play(r, c, s.symbol(), -1, -1));
}

const wchar_t* type_name(bgf::PlayerType t) {
    if (t == bgf::PlayerType::HUMAN) return L"Human";
    if (t == bgf::PlayerType::RANDOM) return L"Random";
    return L"Smart AI";
}

void draw_menu() {
    text({ 0, 35, W, 100 }, L"FCAI Board Games", 48, TEXT, true);
    text({ 0, 100, W, 135 }, L"CS213 - Programming II - Assignment 3", 20, MUTED);
    for (int i = 0; i < 11; ++i) {
        int col = i % 3, row = i / 3;
        int x = 65 + col * 300, y = 175 + row * 130;
        RECT r{ x, y, x + 270, y + 100 };
        box(r, PANEL, 22);
        box({ x + 18, y + 25, x + 68, y + 75 }, i % 2 ? P2 : P1, 16);
        text({ x + 18, y + 25, x + 68, y + 75 }, std::to_wstring(i + 1), 24, TEXT, true);
        text({ x + 72, y, x + 270, y + 100 }, GAMES[i].name, 22, TEXT, true);
        g_buttons.push_back({ r, [i] { g_game = i; g_screen = Screen::SETUP; } });
    }
}

void draw_setup() {
    text({ 0, 70, W, 140 }, GAMES[g_game].name, 46, TEXT, true);
    text({ 0, 145, W, 185 }, GAMES[g_game].rules, 19, MUTED);
    const bgf::PlayerType options[3] = { bgf::PlayerType::HUMAN, bgf::PlayerType::RANDOM, bgf::PlayerType::AI };
    for (int p = 0; p < 2; ++p) {
        int x = 130 + p * 390;
        box({ x, 235, x + 350, 560 }, PANEL, 26);
        text({ x, 255, x + 350, 310 }, p ? L"Player 2" : L"Player 1", 30, p ? P2 : P1, true);
        for (int t = 0; t < 3; ++t) {
            int y = 335 + t * 70;
            bgf::PlayerType type = options[t];
            button({ x + 40, y, x + 310, y + 55 }, type_name(type),
                g_types[p] == type ? ACCENT : PANEL2, [p, type] { g_types[p] = type; });
        }
    }
    button({ 270, 615, 480, 675 }, L"Back", PANEL2, [] { g_screen = Screen::MENU; });
    button({ 520, 615, 730, 675 }, L"Start", ACCENT, start_game);
}

void draw_game() {
    Session& s = *g_session;
    Kind k = GAMES[g_game].kind;
    text({ 0, 12, W, 62 }, GAMES[g_game].name, 34, TEXT, true);
    text({ 0, 60, W, 90 }, GAMES[g_game].rules, 17, MUTED);

    std::wstring status;
    COLORREF color;
    if (s.over()) { status = s.message(); color = GOLD; }
    else {
        status = std::wstring(s.turn() ? L"Player 2" : L"Player 1") + L"'s turn  (" + type_name(g_types[s.turn()]) + L")";
        color = s.turn() ? P2 : P1;
    }
    text({ 0, 92, W, 135 }, status, 26, color, true);

    bool side = k == Kind::WORD || k == Kind::NUMERICAL;
    int area_left = side ? 40 : 100, area_w = side ? 560 : 800;
    int top = 148, area_h = 520;
    int rows = s.rows(), cols = s.cols();
    int size = std::min(area_w / cols, area_h / rows);
    size = std::min(size, 150);
    int ox = area_left + (area_w - size * cols) / 2, oy = top + (area_h - size * rows) / 2;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int x = ox + c * size, y = oy + r * size;
            if (k == Kind::DIAMOND && !DiamondBoard::is_playable(r, c)) continue;
            if (k == Kind::PYRAMID) {
                if (c > 2 * r) continue;
                x = ox + (c + 2 - r) * size;
            }
            RECT cellr{ x + 4, y + 4, x + size - 4, y + size - 4 };
            bool selected = (r == g_from_r && c == g_from_c) || (r == g_sel_r && c == g_sel_c);
            box(cellr, selected ? ACCENT : PANEL, 18);
            std::wstring v = s.cell(r, c);
            if (k == Kind::FOUR) {
                disc({ x + 12, y + 12, x + size - 12, y + size - 12 }, v == L"X" ? P1 : v == L"O" ? P2 : BG);
            }
            else if (!v.empty()) {
                COLORREF vc = TEXT;
                if (k == Kind::WORD) vc = TEXT;
                else if (k == Kind::NUMERICAL) vc = (v[0] - L'0') % 2 ? P1 : P2;
                else if (v == L"X" || v == L"S") vc = P1;
                else if (v == L"O" || v == L"U") vc = P2;
                else if (v == L"?") vc = MUTED;
                text(cellr, v, size * 55 / 100, vc, true);
            }
            g_buttons.push_back({ cellr, [r, c] { click_cell(r, c); } });
        }
    }

    bool human = !s.over() && g_types[s.turn()] == bgf::PlayerType::HUMAN;
    if (k == Kind::NUMERICAL) {
        text({ 630, 230, 960, 270 }, L"Pick a number", 22, MUTED);
        for (int n = 1; n <= 9; ++n) {
            bool used = false;
            for (int r = 0; r < 3; ++r)
                for (int c = 0; c < 3; ++c)
                    if (s.cell(r, c) == std::to_wstring(n)) used = true;
            int x = 660 + (n - 1) % 3 * 95, y = 285 + (n - 1) / 3 * 95;
            RECT r{ x, y, x + 82, y + 82 };
            bool allowed = human && !used && n % 2 == (s.turn() == 0 ? 1 : 0);
            box(r, g_number == n ? ACCENT : allowed ? PANEL2 : PANEL);
            text(r, std::to_wstring(n), 34, allowed ? TEXT : RGB(75, 82, 105), true);
            if (allowed) g_buttons.push_back({ r, [n] { g_number = n; } });
        }
    }
    if (k == Kind::WORD) {
        text({ 620, 180, 980, 220 }, g_sel_r < 0 ? L"Pick a cell first" : L"Pick a letter (or type it)", 20, MUTED);
        for (int i = 0; i < 26; ++i) {
            int x = 640 + i % 5 * 66, y = 235 + i / 5 * 66;
            char letter = static_cast<char>('A' + i);
            bool allowed = human && g_sel_r >= 0;
            RECT r{ x, y, x + 58, y + 58 };
            box(r, allowed ? PANEL2 : PANEL);
            text(r, std::wstring(1, letter), 26, allowed ? TEXT : RGB(75, 82, 105), true);
            if (allowed) g_buttons.push_back({ r, [letter] { after_move(g_session->play(g_sel_r, g_sel_c, letter, -1, -1)); } });
        }
    }

    button({ 285, 690, 490, 742 }, L"Menu", PANEL2, [] { g_session.reset(); g_screen = Screen::MENU; schedule_ai(); });
    button({ 510, 690, 715, 742 }, L"Restart", ACCENT, start_game);
}

struct View { double scale; int x, y; };

View view_of(HWND hwnd) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    double scale = std::min(rc.right / double(W), rc.bottom / double(H));
    if (scale <= 0) scale = 1;
    return { scale, int((rc.right - W * scale) / 2), int((rc.bottom - H * scale) / 2) };
}

void render(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateCompatibleBitmap(screen, rc.right, rc.bottom);
    HGDIOBJ old = SelectObject(mem, bmp);
    HBRUSH bg = CreateSolidBrush(BG);
    FillRect(mem, &rc, bg);
    DeleteObject(bg);

    View v = view_of(hwnd);
    SetGraphicsMode(mem, GM_ADVANCED);
    XFORM t{ FLOAT(v.scale), 0, 0, FLOAT(v.scale), FLOAT(v.x), FLOAT(v.y) };
    SetWorldTransform(mem, &t);
    g_dc = mem;
    g_buttons.clear();
    if (g_screen == Screen::MENU) draw_menu();
    else if (g_screen == Screen::SETUP) draw_setup();
    else draw_game();
    ModifyWorldTransform(mem, nullptr, MWT_IDENTITY);

    BitBlt(screen, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        render(hwnd);
        return 0;
    case WM_SIZE:
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_LBUTTONDOWN: {
        View v = view_of(hwnd);
        POINT p{ LONG((GET_X_LPARAM(lp) - v.x) / v.scale), LONG((GET_Y_LPARAM(lp) - v.y) / v.scale) };
        for (auto& b : g_buttons) {
            if (PtInRect(&b.rect, p)) {
                auto action = b.action;
                action();
                InvalidateRect(hwnd, nullptr, FALSE);
                break;
            }
        }
        return 0;
    }
    case WM_CHAR:
        if (g_screen == Screen::GAME && g_session && GAMES[g_game].kind == Kind::WORD && g_sel_r >= 0) {
            wchar_t ch = static_cast<wchar_t>(wp);
            if (ch >= L'a' && ch <= L'z') ch = ch - L'a' + L'A';
            if (ch >= L'A' && ch <= L'Z') {
                after_move(g_session->play(g_sel_r, g_sel_c, static_cast<char>(ch), -1, -1));
                InvalidateRect(hwnd, nullptr, FALSE);
            }
        }
        return 0;
    case WM_TIMER:
        KillTimer(hwnd, 1);
        if (g_screen == Screen::GAME && g_session && !g_session->over()) {
            g_session->step_ai();
            schedule_ai();
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void find_dictionary() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring dir(path);
    dir.erase(dir.find_last_of(L"\\/"));
    SetCurrentDirectoryW(dir.c_str());
    if (GetFileAttributesW(L"dic.txt") == INVALID_FILE_ATTRIBUTES &&
        GetFileAttributesW(L"..\\dic.txt") != INVALID_FILE_ATTRIBUTES)
        SetCurrentDirectoryW(L"..");
}

int main() {
    SetProcessDPIAware();
    FreeConsole();
    find_dictionary();
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = wnd_proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"FCAIBoardGames";
    RegisterClassW(&wc);

    RECT work;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    double fit = std::min((work.right - work.left) * 0.9 / W, (work.bottom - work.top) * 0.88 / H);
    RECT r{ 0, 0, LONG(W * fit), LONG(H * fit) };
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    g_hwnd = CreateWindowW(wc.lpszClassName, L"FCAI Board Games", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, nullptr, nullptr, inst, nullptr);
    ShowWindow(g_hwnd, SW_SHOW);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
