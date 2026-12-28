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

    virtual void handleMessage(cMessage *msg);
};

}
