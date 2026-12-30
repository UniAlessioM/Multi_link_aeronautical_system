package multi_link_aeronautical_system;

simple GroundStation
{
    parameters:
        int K = default(1);
        int N = default(1);
        int L @unit(b);

    	@signal[e2eDelay](type=simtime_t);
    	@statistic[e2eDelay](title="End-to-end delay"; unit=ms; record=count,mean,max,vector);

    gates:
        input packetIn[K];
}
