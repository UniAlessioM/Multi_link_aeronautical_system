package multi_link_aeronautical_system;

simple GroundStation
{
    parameters:
        int L @unit(b);

    	@signal[e2eDelay](type=simtime_t);
    	@statistic[e2eDelay](title="End-to-end delay"; unit=ms; record=count,mean,max,vector);

    gates:
        input packetIn[];
}
