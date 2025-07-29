#include <iostream>

#include "window.h"

int main() {
  OpenGlWindow opw{windows_width, windows_height, "MyWindow"};
  opw.Run();
  return 0;
}