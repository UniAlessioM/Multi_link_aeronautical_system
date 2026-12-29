#include "Aircraft.h"

Define_Module(Aircraft);

void Aircraft::initialize(){
    timer_ = new cMessage;
    expLambda_ = 1.0/par("T").doubleValue();

    generateNextPacket();
}


void Aircraft::handleMessage(cMessage* msg){

    if(msg->isSelfMessage() && msg == timer_){
        Packet* packet = new Packet(par("L").intValue(), par("id").intValue());

        send(packet, "packetOut");
        generateNextPacket();
    }
}


void Aircraft::generateNextPacket(){
    simtime_t nextGen = exponential(expLambda_);
    scheduleAt(simTime() + nextGen, timer_);
}

