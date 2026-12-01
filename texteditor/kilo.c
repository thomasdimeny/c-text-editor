#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#define CTRL_KEY(k) ((k) & 0x1f)

// terminal
struct editorConfig {
  int screenrows;
  int screencols;
  struct termios orig_termios;
};

struct editorConfig E;

void die(char *s) {  // clear screen when exiting on error
  write(STDOUT_FILENO, "\x1b[2j", 4);
  write(STDOUT_FILENO, "\x1b[H]", 3);

  perror(s);
  exit(1);
}
// for user- disable raw mode once we are done
void disableRawMode() {

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &E.orig_termios) == -1)
    die("tcsetattr");
}

// start raw mode at program start
void enableRawMode() {

  if (tcgetattr(STDIN_FILENO, &E.orig_termios) == -1)
    die("tcgetattr");

  atexit(disableRawMode);

  struct termios raw = E.orig_termios;

  // set several  flags  to "off" with the bitwise negation operator ->
  // this disables echoing and canonical mode
  raw.c_iflag &= ~(ICRNL | IXON | BRKINT | INPCK | ISTRIP);
  // turn off output processing-
  raw.c_oflag &= ~(OPOST);
  raw.c_cflag |= (CS8);
  raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 1;
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
    die("tcsetattr");
}

char editorReadKey() {
  int nread;
  char c;
  // read in one byte at a time, if error then kill read process until next
  // keypress
  while ((nread = read(STDIN_FILENO, &c, 1) != 1)) {
    // error check
    if (nread == -1 && errno == EAGAIN)
      die("read");
  }
  return (c);
}

int getCursorPosition(int *rows, int *cols){
  char buf[32]; 
  unsigned int i = 0; 

  if(write(STDOUT_FILENO), "\x1b[6n", 4) != 4) return -1; 
  printf("\r\n"); 
  char c; 
  while (i < sizeof(buf) -1) {
    if (read(STDIN_FILENO, &buf[i], 1) != 1) break; 
    if (buf[i] == 'R') break; 
    i++; 
  }
  buf[i] = '\0'; 
  printf("\r\n&buf[1]: '%s'\r\n", &buf[1])
  editorReadKey(); 
  return -1; 

}


int getWindowSize(int *rows, int *cols) {

  struct winsize ws;

  if (1 || ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
    if (write(STDOUT_FILENO, "\x1b[999C\x1b[999B", 12) != 12)
      return getCursorPosition(rows,cols); 
    editorReadKey();
    return -1
  } else {
    *cols = ws.ws_col;
    *rows = ws.ws_row;
    return 0;
  }
}

// output//
void editorDrawRows() {
  int y;
  for (y = 0; y < E.screenrows; y++) {
    write(STDOUT_FILENO, "~\r\n", 3);
  }
}

void editorRefreshScreen() {
  // write to terminal: escape character (\x1b)
  //  escape is followed by a [
  //  2j is the clear full screen command (j is erase in display, 2 is whole
  //  screen)
  write(STDOUT_FILENO, "\x1b[2j", 4);
  // move cursor to top of screen
  write(STDOUT_FILENO, "\x1b[H]", 3);

  editorDrawRows();

  write(STDOUT_FILENO, "\x1b[H]", 3);
}

// input //
void editorProcessKeypress() {
  char c = editorReadKey();

  switch (c) {
    // handle exit function
  case CTRL_KEY('q'):
    // clearn screen on exit
    write(STDOUT_FILENO, "\x1b[2j", 4);
    write(STDOUT_FILENO, "\x1b[H]", 3);
    exit(0);
    break;
  }
}

// init //
void initEditor() {

  if (getWindowSize(&E.screenrows, &E.screencols) == -1)
    die("getWindowSize");
}

int main() {
  enableRawMode();
  initEditor();

  while (1) {
    // read is open perpetually here, waiting for keypress.
    editorRefreshScreen();
    editorProcessKeypress();
  }
  return 0;
};
