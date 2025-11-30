#include "network/ServerRunner.h"
#include "pch.h"
#include <iostream>


int main() {
  int nRetCode = 0;

  std::cout << "RemoteControl Server starting..." << std::endl;

  try {
    ServerRunner runner(12345); // Default port
    nRetCode = runner.Run();
  } catch (const std::exception &ex) {
    std::cerr << "Exception: " << ex.what() << std::endl;
    nRetCode = 1;
  }

  return nRetCode;
}
