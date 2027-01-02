#pragma once

#include <omnetpp.h>
using namespace omnetpp;
using namespace std;

#include "Packet.h"

#include <queue>

class DataLink : public cSimpleModule{

    queue<pair<Packet* , simtime_t>> waitingPackets; //The list of packets waiting to be served - front is currently on process
    cMessage* serviceEnd;               //Signal to schedule service end on current packet
    simsignal_t queueSignal;
    simsignal_t queueTimeSignal;

protected:

    virtual void initialize();

    void emitQueueLength();

    virtual void handleMessage(cMessage* msg);

    /**
     * @brief Handle end of service on the current packet: send of current packet and start on processing next eventual packet
     * @note No arguments needed - it's implicitly the front of queue
     */
    virtual void handleServiceEnd();
    /**
     * @brief Handle arrival of new packet
     */
    virtual void handleIncomingPacket(Packet* incoming);
    /**
     * @brief Simulate work on current packet: extract a service time and schedule serviceEnd accordingly
     */
    virtual void startService();

public:

    DataLink();
    ~DataLink();

};
