#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Packet.h"

#include <queue>

class DataLink : public cSimpleModule{

    std::queue<Packet*> waitingPackets; //The list of packets waiting to be served - front is currently on process
    cMessage* serviceEnd;               //Signal to schedule service end on current packet

public:
    DataLink();
    ~DataLink();

protected:

    simsignal_t queueSignal;
    virtual void initialize() override;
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
};
