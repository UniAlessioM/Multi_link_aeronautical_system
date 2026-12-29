#pragma once

#include <omnetpp.h>
using namespace omnetpp;
using namespace std;

#include <map>
#include "Packet.h"

/**
 * @brief The reference Ground Station to which DataLinks send their traffic
 * @todo design
 */
class GroundStation : public cSimpleModule{

    map<pair<simtime_t,unsigned>,unsigned> packet_tracker;

protected:

    virtual void handleMessage(cMessage *msg);
};

