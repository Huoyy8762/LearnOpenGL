#include <iostream>
#include "window.h"

int main() {
  OpenGlWindow opw{800,600,"MyWindow"};
  opw.Run();
  return 0;
}