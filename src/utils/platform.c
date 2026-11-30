#include "platform.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <conio.h>
#include <windows.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <sys/ioctl.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#endif

#define DEFAULT_COLS 80
#define DEFAULT_ROWS 30

static int initialized = 0;
static int handlers_registered = 0;

// Windows
#ifdef _WIN32

static UINT old_output_cp;
static DWORD old_out_mode;
static int out_mode_saved = 0;

static void os_enter(void) {
  HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

  old_output_cp = GetConsoleOutputCP();
  SetConsoleOutputCP(CP_UTF8);

  if (GetConsoleMode(out, &old_out_mode)) {
    out_mode_saved = 1;
    SetConsoleMode(out, old_out_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
  }
}

static void os_leave(void) {
  if (out_mode_saved) {
    SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), old_out_mode);
    out_mode_saved = 0;
  }
  SetConsoleOutputCP(old_output_cp);
}

int plat_getkey(void) {
  int c;

  fflush(stdout);
  c = _getch();

  if (c == 0 || c == 224) {
    c = _getch();
    switch (c) {
    case 72:
      return KEY_UP;
    case 80:
      return KEY_DOWN;
    case 75:
      return KEY_LEFT;
    case 77:
      return KEY_RIGHT;
    default:
      return KEY_NONE;
    }
  }

  if (c == 27)
    return KEY_ESC;

  if (c == '\r' || c == '\n')
    return KEY_ENTER;

  return c;
}

void plat_flush_input(void) {
  while (_kbhit())
    _getch();
}

void plat_sleep(int ms) {
  fflush(stdout);
  Sleep((DWORD)ms);
}

void plat_get_size(int *cols, int *rows) {
  CONSOLE_SCREEN_BUFFER_INFO info;

  if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)) {
    *cols = info.srWindow.Right - info.srWindow.Left + 1;
    *rows = info.srWindow.Bottom - info.srWindow.Top + 1;
  } else {
    *cols = DEFAULT_COLS;
    *rows = DEFAULT_ROWS;
  }
}

// macOS / Linux
#else

static struct termios old_termios;
static int termios_saved = 0;

static void os_enter(void) {
  struct termios raw;

  if (tcgetattr(STDIN_FILENO, &old_termios) != 0)
    return;

  termios_saved = 1;

  raw = old_termios;
  raw.c_lflag &= ~(ICANON | ECHO);
  raw.c_cc[VMIN] = 1;
  raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

static void os_leave(void) {
  if (termios_saved) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
    termios_saved = 0;
  }
}

int plat_getkey(void) {
  unsigned char buf[8];
  ssize_t n;

  fflush(stdout);
  n = read(STDIN_FILENO, buf, sizeof buf);
  if (n <= 0) {
    return KEY_NONE;
  }

  if (buf[0] == 27 && n >= 3 && (buf[1] == '[' || buf[1] == 'O')) {
    switch (buf[2]) {
    case 'A':
      return KEY_UP;
    case 'B':
      return KEY_DOWN;
    case 'C':
      return KEY_RIGHT;
    case 'D':
      return KEY_LEFT;
    default:
      return KEY_NONE;
    }
  }

  if (buf[0] == 27)
    return n == 1 ? KEY_ESC : KEY_NONE;

  if (buf[0] == '\r' || buf[0] == '\n')
    return KEY_ENTER;

  return buf[0];
}

void plat_flush_input(void) { tcflush(STDIN_FILENO, TCIFLUSH); }

void plat_sleep(int ms) {
  struct timespec ts;

  fflush(stdout);
  ts.tv_sec = ms / 1000;
  ts.tv_nsec = (long)(ms % 1000) * 1000000L;
  nanosleep(&ts, NULL);
}

void plat_get_size(int *cols, int *rows) {
  struct winsize ws;

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 &&
      ws.ws_row > 0) {
    *cols = ws.ws_col;
    *rows = ws.ws_row;
  } else {
    *cols = DEFAULT_COLS;
    *rows = DEFAULT_ROWS;
  }
}

#endif

// 공통
static void on_signal(int sig) {
  (void)sig;
  plat_shutdown();
  _Exit(1);
}

void plat_init(void) {
  if (initialized)
    return;

  setvbuf(stdout, NULL, _IOFBF, 16384);
  os_enter();
  initialized = 1;

  if (!handlers_registered) {
    atexit(plat_shutdown);
    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);
    handlers_registered = 1;
  }

  printf("\x1b[?1049h\x1b[?25l\x1b[2J\x1b[H");
  fflush(stdout);
}

void plat_shutdown(void) {
  if (!initialized)
    return;

  initialized = 0;
  printf("\x1b[0m\x1b[?25h\x1b[?1049l");
  fflush(stdout);

  os_leave();
}
