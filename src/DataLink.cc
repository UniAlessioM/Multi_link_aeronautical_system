#include "DataLink.h"

Define_Module(DataLink);

DataLink::DataLink(){
    serviceEnd = new cMessage;
}

DataLink::~DataLink(){
    cancelAndDelete(serviceEnd);       // cancels it if scheduled, then deletes it

    while (!waitingPackets.empty()) {  // frees packets still in the queue
        delete waitingPackets.front();
        waitingPackets.pop();
    }
}

void DataLink::initialize(){
    queueSignal = registerSignal("queue");
    emit(queueSignal, 0L);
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
    emitQueueLength();

    if(!waitingPackets.empty()) startService();
}

void DataLink::handleIncomingPacket(Packet* incoming){
    waitingPackets.push(incoming);
    emitQueueLength();
    if(waitingPackets.size() == 1)
        startService();
}

void DataLink::startService(){
    simtime_t serviceTime = par("distTime").doubleValue() + waitingPackets.front()->getSize() / par("C").doubleValue();
    
    EV_INFO << "Service time " << serviceTime << endl;

    scheduleAt(simTime() + serviceTime, serviceEnd);
}

void DataLink::emitQueueLength(){
    // il primo elemento è in servizio, quindi non sta aspettando
    long inAttesa = waitingPackets.empty() ? 0 : waitingPackets.size() - 1;
    emit(queueSignal, inAttesa);
}

