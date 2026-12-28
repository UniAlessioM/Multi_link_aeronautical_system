#pragma once

#include "Aircraft.h"

namespace AircraftSimulation{

Define_Module(Aircraft);

void Aircraft::initialize(){
    timer_ = new cMessage;
    expLambda_ = 1.0/par("T");

    generateNextPacket();
}


void Aircraft::handleMessage(cMessage* msg){

    if(msg->isSelfMessage() && msg == timer_){
        Packet* packet = new Packet;
        int numChannels = par("numChannels");

        send(packet, "packetOut");
        generateNextPacket();
    }
}


void Aircraft::generateNextPacket(){
    simtime_t nextGen = exponential(expLambda_);
    scheduleAt(simTime() + nextGen, timer_);
}

}
