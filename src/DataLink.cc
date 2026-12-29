#include "DataLink.h"

Define_Module(DataLink);

void DataLink::handleMessage(cMessage* msg){
    if(!msg->isSelfMessage()) {
        Packet* incoming = check_and_cast<Packet*>(msg);

        simtime_t serviceTime = par("distTime").doubleValue() + incoming->getSize() / par("C").doubleValue();
        
        EV_INFO << "Service time " << serviceTime << endl;

        scheduleAt(simTime() + serviceTime, msg);
    }
    else {
        send(msg, "packetToGS");
    }

}

