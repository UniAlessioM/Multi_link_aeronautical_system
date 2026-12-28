#pragma once

#include "LogicSingle.h"

namespace LogicSingleSimulation{

Define_Module(LogicSingle);

void LogicSingle::handleMessage(cMessage* msg){

    int targetChannel = intuniform(0, par("numChannels").intValue() - 1);
    send(msg, "channelOut", targetChannel);
}

}
