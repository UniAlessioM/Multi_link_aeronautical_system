#pragma once

#include "DataLink.h"

namespace DataLinkSimulation{

Define_Module(DataLink);

DataLink::handleMessage(cMessage* msg){
    if(!msg->isSelfMessage()) {

        simtime_t serviceTime = exponential(par("D").doubleValue()) + 
            (par("L").doubleValue() / par("C").doubleValue()); 
            
        scheduleAt(simTime() + serviceTime, msg);
    }
    else {
        send(msg, "packetToGS");
    }

}

}
