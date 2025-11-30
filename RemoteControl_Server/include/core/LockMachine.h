#pragma once
#include "../network/ServerSocket.h"
#include "Enities.h"


void LockMachine(CServerSocket &serverSocket, const Cpacket &packet);
void UnlockMachine(CServerSocket &serverSocket, const Cpacket &packet);