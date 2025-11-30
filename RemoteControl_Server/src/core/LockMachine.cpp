#include "LockMachine.h"
#include "core/Enities.h"
#include "network/ServerSocket.h"
#include <iostream>
#include <windows.h>

// Function to lock the machine
void LockMachine(CServerSocket &serverSocket, const Cpacket &packet) {
  std::cout << "LockMachine: Attempting to lock workstation..." << std::endl;

  if (LockWorkStation()) {
    std::cout << "LockMachine: LockWorkStation succeeded." << std::endl;
    // Send confirmation packet
    Cpacket response(CMD_LOCK_MACHINE, {});
    serverSocket.SendPacket(response);
  } else {
    std::cerr << "LockMachine: LockWorkStation failed. Error: "
              << GetLastError() << std::endl;
  }
}

// Function to unlock the machine
void UnlockMachine(CServerSocket &serverSocket, const Cpacket &packet) {
  std::cout << "UnlockMachine: Automatic unlock is not supported with "
               "LockWorkStation."
            << std::endl;
  std::cout << "User must manually unlock the screen." << std::endl;

  // We can still send a response saying we received the command,
  // but we can't actually unlock it.
  // Or maybe we shouldn't send anything if we failed?
  // Let's send a response so the client knows we processed it.
  Cpacket response(CMD_UNLOCK_MACHINE,
                   {}); // Maybe add a payload saying "Not Supported"?
  serverSocket.SendPacket(response);
}