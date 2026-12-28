#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Packet.h"

namespace AircraftSimulation{

/**
 * @brief Element that generates packets that are sent to a Ground Station via a selected Data Link
 * @todo design
 */
class Aircraft : public cSimpleModule{

    cMessage* timer_;
    simtime_t expLambda_;

    /**
     * @brief
     */
    void generateNextPacket();

protected:
    /**
     * @brief Initialization method (req.by cSimpleModule)
     */
    virtual void initialize();

    /**
     * @brief Handle timers associated with packet generation
     */
    virtual void handleMessage(cMessage* msg);

};

}
