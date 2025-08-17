#include <reg51.h>

// Define control pins
sbit registerSelect = P1^0;
sbit readWrite = P1^1;
sbit enable = P1^2;

// Function declarations
void delay(unsigned int milliseconds);
void sendCommand(unsigned char command);
void sendData(unsigned char Data);
void scroller (unsigned int scroll);
void displayLine(const unsigned char *text, unsigned char position);

// Array of pointers to strings stored in ROM
const unsigned char code * const displayText[] = {
    "  CSU1075 - CO  ",
    "By Dr. BB Sharma",
    "Project Work for",
    "https://dmj.one ",
    "  Visit us for  ",
    "more educational",
    "    contents.   ",
    " See you there! ",
		"  Thankyou for  ",
	  "  visiting us.  ",
	  "https://dmj.one ",
};

// Array of LCD line addresses
const unsigned char lineAddresses[] = {0x80, 0xC0, 0x90, 0xD0};

void main(void)
{
		unsigned char i;
		sendCommand(0x38); // Initialize LCD
    sendCommand(0x0C); // Display ON, Cursor OFF
    sendCommand(0x01); // Clear display
    sendCommand(0x06); // Entry mode set: Increment cursor
  
		// Display each line from the array
		for (i = 0; i < sizeof(displayText) / sizeof(displayText[0]); i++) {
        displayLine(displayText[i], lineAddresses[i % 4]);
        if (i % 4 == 3) { // After every 4 lines, pause and clear display
            delay(200);
            sendCommand(0x01);
        }			
    }  
	
		while(1) {
				scroller (0x18); // 0x18 = left || 0x1C = Scroll right        
		}
}

void displayLine(unsigned char *text, unsigned char position) {
    unsigned int i;
    sendCommand(position); // Set cursor position
    for (i = 0; text[i] != '\0'; i++)
        sendData(text[i]);
}

void scroller (unsigned int scroll) {
		unsigned int i;	
		for(i = 0; i < 16; i++) {
       sendCommand(scroll);
       delay(30);
    }
}

void delay(unsigned int milliseconds) {
    unsigned int i, j;
    enable = 1;
    for (i = 0; i < milliseconds; i++)
        for (j = 0; j < 1275; j++);
    enable = 0;
}

void sendCommand(unsigned char command) {
    registerSelect = 0;
    readWrite = 0;
    P2 = command;
    delay(20);
}

void sendData(unsigned char Data) {
    registerSelect = 1;
    readWrite = 0;
    P2 = Data;
    delay(1);
}
