//----------includes----------//

#include <unistd.h> //adds read and STDIN_FILENO
#include <termios.h> //terminal attributes
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <errno.h>

//----------data----------//

struct termios orig_termios;

//----------terminal----------//

//prints an error message and kills the program
void die(const char* s) {
	perror(s);
	exit(1);
}

void disableRawMode() {
	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1) die("tcsetattr");
}

//turns off echoing while typing
void enableRawMode() {
	//read terminal attributes into a struct
	if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) die("tcgetattr");
	atexit(disableRawMode); //sets function to be called when the program terminates
	
	struct termios raw = orig_termios;
	
	//modify attributes
	raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
	raw.c_oflag &= ~(OPOST);
	raw.c_cflag |= (CS8);
	raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
	raw.c_cc[VMIN] = 0; //minimum number of input bytes before read() can return
    raw.c_cc[VTIME] = 1; //max amount of time to wait for input(100 millis)
	
	//pass atributes back
	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr");
}

//----------init----------//

int main() {
	enableRawMode();
	
	while (1) { 
		char c = '\0';
		//reads 1 byte from standard input
		if (read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN) die("read");
		if (iscntrl(c)){ //checks for control chars
			printf("%d\r\n", c);
		} 
		else {
			printf("%d ('%c')\r\n", c, c);
		}
		if (c == 'q') break; //breaks if user inputs q
	}
	
	return 0;
}