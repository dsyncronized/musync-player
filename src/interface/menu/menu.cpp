#include "menu.h"
#include "oled/oled.h"

void printArray(const char *a[], int size) {
  display.setCursor(0, 0);
  display.println("Back");

  for (int i = 0; i < size; i++) {
    display.println(a[i]);
  }
}
