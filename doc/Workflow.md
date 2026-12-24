# Objectives and KPIs

## Objective 
> Determine, by simulation, which of policies "_Single-path trasmission_" and "_Multi-path trasmission_" is better. For scenarios that vary in $N \in \{5,10,50\}$ number of planes and $K \in \{5,10,50\}$ number of channels; since delay is critical for aeronautical communication. Policy A is better than B if its mean delay is lower, with non-overlapping confidence intervals ($95^{th}$ percentile) under stability ($\rho < 1$).

## KPIs
> Rememeber by assignment *Evaluate at least the end-to-end delay of messages*
* **Mean end-to-end delay (overall and per plane)**  [95th percentile]
* Mean across planes of the delay standard deviation [95th percentile]
* Mean throughput per plane                          [95th percentile]

# Modeling and evaluation

## Modeling
> Given the assumption:
> * No lost packet $\Rightarrow$ Error probability is negligeble
> * No variance in the link $\Rightarrow$ Assumed ideal channel condition and negligeble variance in distance
> * Independece between $T$ and $D$

```mermaid
graph LR

    DecisionRule["Decision Rule"]
    subgraph Planes["Planes"]
        direction LR
        MorePlanes["..."] --> DecisionRule
        PlaneN["Plane N"] --> DecisionRule
        Plane1["Plane 1"] --> DecisionRule
    end

    subgraph Channels["Channels"]
        direction LR
        DecisionRule --> Channel1["Channel 1"]
        DecisionRule --> MoreChannel["..."]
        DecisionRule --> ChannelK["Channel K"]
    end
    Channel1 --> GroundTower["Ground Tower"]
    MoreChannel --> GroundTower
    ChannelK --> GroundTower
```

## Evaluation

We based our Aeronautical comunication system on the ADS-B (_Automatic Dependent Surveillance–Broadcast_) protocol, using the 1090 MHz Extended Squitter (1090ES) link that established an average physical data rate of 1 Mbps. The packet size is 112 bits, 56 of which make up the actual ADS-B message, while the remaining 56 contain other information (like the CRC bits). 
According to this standard, an aircraft in flight typically transmits 2 position messages and 2 velocity messages per second, plus identification and other less frequent data, so we assume that each aircraft send about 5 messages per seconds.
So given ideal channel condition, so comunication happen in LoS codition with low interference, we have assumed the trasmitted bit error probability as $P_b = 10^{-6}$ so considering independent between bits the probabiity of reciving a wrong message is:

$$P_{112} = 1 - (1 - 10^{-6})^{112} \approx 0.000112 \Rightarrow 0.0112\%$$

The 24-bit CRC detects all patterns of up to 5 bit errors, so the probability of an undetected error is bounded by the probability of 6 or more errors:

$$P_{Pkt:112} \approx \binom{112}{6} (10^{-6})^{6} (1-10^{-6})^{106} \approx 2.392 \cdot 10^{-27}$$

So we can assume no errors are recived, and we can omit retrassmission. Lastly it's resanable to assume that the time for a plane to generate a message is independent from the time required to access the channel. 

> Theoretical comparison

Given the assumptions and justifications described above, we define our system under queueing theory rules. we analize firstlt message generation; There are $N$ aircraft, and each generates a message every $T$ time, where $T$ is an exponential random variable with rate $\lambda$. To us is useull to know when a new message from any aircraft gest generated, this can be model as minimum between all the $N$ exponetial RVs. As seen in the course, this can be expressed as exponential variabile with rate $N\lambda$. We can now start to analize the two operating modes:

* **Single-path:** As stated in the specification, each link is chosen with uniform probability. Each link therefore receives a new packet with rate $N\lambda/K$, where $K$ is the number of links. The service time of a packet is $S = D + L/C$. Since $L/C$ is constant and $D$ is random, $S$ has the same variance as $D$ but a larger mean, so its distribution differs from that of $D$. The system can be summarized in Kendall's notation as $K$ independent M/G/1 queues.

<p align="center">
    <img src="img/Single_path.png" alt="Figure: Single-Path" height="300">
</p>

* **Multi-path:** Each message is divided into $K$ sub-packets, one for each link. Each link receives arrivals of rate $N\lambda$. The service time of a sub-packet is $S = D + \frac{L/K}{C}$. The constant term is smaller, but each sub-packet draws its own independent value of $D$. Each link is again an M/G/1 queue. However, the queues are not independent, since their arrivals are simultaneous, the message delay is the maximum of the $K$ sub-packet delays.

<p align="center">
    <img src="img/Multi_path.png" alt="Figure: Single-Path" height="300">
</p>

# Defining factors

## Factors
* N : Aircraft Number, \{5,10,50\}
* K : Channels, \{5,10,50\}

## Parameters
* L : Packet Size \{1024\}
* C : Data Link Bandwidth \{512[B/s]\} (?)
-- RANDOM VARIABLEs CHARACTERISTICS
* T : Inter Packet Time (eg Reciprocal of Packet Arrival Rate) (exp) \{[s]\}
* D : Overhead Delay (exp|log-normal) \{[s]\}

# Implementation and verification

# Calibration

# Design of experiment

# Running Simulation

# Data Analysis