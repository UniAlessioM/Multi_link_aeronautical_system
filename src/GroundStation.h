#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include <map>
#include "Packet.h"

namespace AircraftSimulation{

/**
 * @brief The reference Ground Station to which DataLinks send their traffic
 * @todo design
 */
class GroundStation : public cSimpleModule{

    std::map<std::pair<simtime_t,unsigned>,unsigned> packet_tracker;

protected:
    /**
     * @brief Initialization method (req.by cSimpleModule)
     */
    virtual void initialize();

    /**
     * @brief Handle packet reception (flow tagging, message track, ecc.)
     */
    virtual void handleMessage(cMessage *msg);

};

}
