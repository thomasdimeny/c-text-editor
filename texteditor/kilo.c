#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios orig_termios;

// for user- disable raw mode once we are done
void disableRawMode() { tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); }

// start raw mode at program start
void enableRawMode() {

  tcgetattr(STDIN_FILENO, &orig_termios);

  atexit(disableRawMode);

  struct termios raw = orig_termios;

  // set several  flags  to "off" with the bitwise negation operator ->
  // this disables echoing and canonical mode
  raw.c_iflag &= ~(ICRNL | IXON | BRKINT | INPCK | ISTRIP);
  // turn off output processing-
  raw.c_oflag &= ~(OPOST);
  raw.c_cflag |= (CS8);
  raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 1;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

// main
int main() {
  enableRawMode();

  char c = '\0';

  while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q') {
    if (iscntrl(c)) {
      printf("%d\n", c);
    } else {
      printf("%d ('%c')\n", c, c);
    }
  };
  return 0;
}
