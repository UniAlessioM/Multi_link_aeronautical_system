#pragma once
#include "Packet.h"

class Fragment : public Packet {
    int index;

public:
    Fragment(int bitSize, int aircraftID, simtime_t genTime, int index) :
        Packet(bitSize, aircraftID, genTime), index(index) {}

    int getIndex(){
        return index;
    }


};
