#pragma once

#include "Aircraft.h"

namespace AircraftSimulation{

Define_Module(Aircraft);

/**
 * @todo implement
 */
Aircraft::initialize(){
    this->generate = new cMessage;
    generateNextPacket();
}

/**
 * @todo implement - required: self message are used to simulate delays
 */
Aircraft::handleMessage(cMessage* msg){
    //
    if(msg->isSelfMessage() && msg==generate){
        Packet* packet = new Packet;
        destModule = <...>;
        destGate = <...>;
        sendDirect(packet , propDelay , txDuration , destModule , destGate);
        generateNextPacket();
    }
}

/**
 * @todo implement
 */
Aircraft::generateNextPacket(){

}

}
