package multi_link_aeronautical_system;

simple DataLink
{
    parameters:
        double C @unit(bps) = default(1Mbps); //Bandwidth
        volatile double distTime @unit(s);    //Service time - extracted anew every call

		@signal[queueLenght](type=long);
		@statistic[queueLenght](title="Queue length"; record=timeavg,max,vector; interpolationmode=sample-hold);

        @signal[queueTime](type=simtime_t);
        @statistic[queueTime](title="Queue time"; unit=s; record=mean,max,vector,histogram);

    gates:
        input packetIn;
        output packetToGS;
}
