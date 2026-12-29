#include "LogicMulti.h"

Define_Module(LogicMulti);

void LogicMulti::handleMessage(cMessage* msg){

    int K = par("K").intValue();
    Packet* p = check_and_cast<Packet*>(msg);

    int base = p->getSize() / K;
    int resto = p->getSize() % K;

    for (int i = 0; i < K; i++) {
        int bits = base + (i < resto ? 1 : 0);
        send(new Fragment(bits, p->getAircraftID(), p->getGenTime(), i), "channelOut", i);
    }

    delete p;
}

