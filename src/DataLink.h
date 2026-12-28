#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include <list>
#include "Packet.h"

namespace AircraftSimulation{

/**
 * @brief
 * @todo design
 */
class DataLink : public cSimpleModule{

    cMessage* _end;

protected:
    /**
     * @brief Initialization method (req.by cSimpleModule)
     */
    virtual void initialize();

    /**
     * @brief Handle packet reception (flow tagging, queue insertion, ecc.)
     */
    virtual void handleMessage(cMessage *msg);
};

}
