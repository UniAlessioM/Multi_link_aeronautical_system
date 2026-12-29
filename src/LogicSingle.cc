#include "LogicSingle.h"

Define_Module(LogicSingle);

void LogicSingle::handleMessage(cMessage* msg){

    int targetChannel = intuniform(0, par("K").intValue() - 1);
    send(msg, "channelOut", targetChannel);
}

