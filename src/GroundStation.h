#pragma once

#include <omnetpp.h>
using namespace omnetpp;
using namespace std;

#include <map>
#include "Fragment.h"

/**
 * @brief The reference Ground Station to which DataLinks send their traffic
 * @todo design
 */
class GroundStation : public cSimpleModule{

    map<pair<simtime_t,int>,int> packet_tracker;
    simsignal_t delaySignal;

protected:

    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg);

    void e2eDelayEval(Packet* packet);
};

