#pragma once

#include "DataLink.h"

Define_Module(DataLink);

DataLink::handleMessage(cMessage* msg){
    if(!msg->isSelfMessage()) {
        Packet* incoming = check_and_cast<Packet*>(msg);
        simtime_t serviceTime = exponential(par("D").doubleValue()) + 
            (double(incoming->getSize()) / par("C").doubleValue());
            
        scheduleAt(simTime() + serviceTime, msg);
    }
    else {
        send(msg, "packetToGS");
    }

}

