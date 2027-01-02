#include "DataLink.h"

Define_Module(DataLink);

DataLink::DataLink(){
    serviceEnd = new cMessage;
}

DataLink::~DataLink(){
    cancelAndDelete(serviceEnd);

    while (!waitingPackets.empty()) {  
        delete waitingPackets.front().first;
        waitingPackets.pop();
    }
}

void DataLink::initialize(){
    queueSignal = registerSignal("queueLenght");
    emit(queueSignal, 0L);
    queueTimeSignal = registerSignal("queueTime");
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
    
    send(waitingPackets.front().first,"packetToGS");
    waitingPackets.pop();

    emitQueueLength();

    if(!waitingPackets.empty()) startService();
}

void DataLink::handleIncomingPacket(Packet* incoming){
    waitingPackets.push(make_pair(incoming, simTime()));

    emitQueueLength();

    if(waitingPackets.size() == 1)
        startService();
}

void DataLink::startService(){
    simtime_t queueTime = simTime() - waitingPackets.front().second;
    simtime_t serviceTime = par("distTime").doubleValue() + waitingPackets.front().first->getSize() / par("C").doubleValue();
    EV_INFO << "Service time: " << serviceTime << " - Queue time: "<< queueTime << endl;

    #ifndef NDEBUG
        waitingPackets.front().first->knownDelay = queueTime + serviceTime;
        EV_DEBUG << "Packet current delay: " << waitingPackets.front().first->knownDelay << std::endl;
    #endif
    emit(queueTimeSignal, queueTime);
    scheduleAt(simTime() + serviceTime, serviceEnd);
}

void DataLink::emitQueueLength(){
    // il primo elemento è in servizio, quindi non sta aspettando
    long inAttesa = waitingPackets.empty() ? 0 : waitingPackets.size() - 1;
    emit(queueSignal, inAttesa);
}

