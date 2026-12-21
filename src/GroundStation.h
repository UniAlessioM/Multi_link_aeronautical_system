#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include <list>
#include "Packet.h"

namespace AircraftSimulation{

/**
 * @brief The reference Ground Station to which Aircraft hooks to
 * @todo design
 */
class GroundStation : public cSimpleModule{
protected:
    std::list<int>* receiver; // Pack of receivers (Data Links) modeled as waiting list
public:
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
