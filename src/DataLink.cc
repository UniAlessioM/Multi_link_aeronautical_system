#include "DataLink.h"

Define_Module(DataLink);

DataLink::DataLink(){
    serviceEnd = new cMessage;
}

DataLink::~DataLink(){
    delete serviceEnd;
}

void DataLink::handleMessage(cMessage* msg){
    if(msg->isSelfMessage() && msg == serviceEnd)
        handleServiceEnd();
    else if(dynamic_cast<Packet*>(msg))
        handleIncomingPacket(check_and_cast<Packet*>(msg));
    else
        return;
}

void DataLink::handleServiceEnd(){
    if(waitingPackets.empty())
        return;

    send(waitingPackets.front(),"packetToGS");
    waitingPackets.pop();

    if(!waitingPackets.empty()) startService();
}

void DataLink::handleIncomingPacket(Packet* incoming){
    waitingPackets.push(incoming);
    if(waitingPackets.size() == 1)
        startService();
}

void DataLink::startService(){
    simtime_t serviceTime = par("distTime").doubleValue() + waitingPackets.front()->getSize() / par("C").doubleValue();
    
    EV_INFO << "Service time " << serviceTime << endl;

    scheduleAt(simTime() + serviceTime, serviceEnd);
}

