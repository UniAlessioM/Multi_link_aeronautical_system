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

We based the sistem on the Areonautical comunication on the ADS-B (_Automatic Dependent Surveillance–Broadcast_), using the 1090 MHz Extended Squitter (1090ES) link that established the physical data rate is 1 Mbps. 
This protocol message consists of 112 bits, 56 of which make up the actual ADS-B message, while the remaining 56 contain other information (for example, the CRC bits). 
According to this standard, an aircraft in flight typically transmits 2 position messages and 2 velocity messages per second, plus identification and other less frequent data, so we assume that each aircraft send about 5 messages per seconds.
So given ideal channel condition, and that most comunication happen in LoS codition we have assumed the trasmitted bit probability as $P_b = 10^{-6}$ so considering independent bit error probability the probabiity of reciving a wrong message is:

$$P_{112} = 1 - (1 - 10^{-6})^{112} \approx 0.000111 \Rightarrow 0.011\%$$

The 24-bit CRC detects all patterns of up to 5 bit errors, so the probability of an undetected error is bounded by the probability of 6 or more errors:

$$P_{Pkt:112} \approx \binom{112}{6} (10^{-6})^{6} (1-10^{-6})^{106} \approx 2.4 \cdot 10^{-27}$$

So we can assume no errors are recived, and we can omit retrassmission. Lastly it's resanable to assume that the time for a plane to generate a message is independent from the time required to access the channel. 

> Theoretical comparison

Having taken in it a count the assumption and their justification describe above, we can try define our system under the queueing theory. Let's firts analize the system when it operates in single path mode; we have $N$ planes that each generate a message at random following indepenedt exponential distribution, so the arrival time of a signgle message from any plane, is the sum of $N$ exponential, that's an _Erlang_ distribution. Each message has a uniform probability $\Pi_{i}$ to be assigned to the $i-th$ channel, each channel has a processing time (required to bring the message to the ground station) that is in the form of $D + L/C$ where $L$ and $C$ are costant, so they fraction is too, and $D$ is a random variabile. Summing to a radom variabile a costant dosen't change it's distribution, so al together we have consider the system like a $E_{N}/M/K$ when the $D$ delay is exponetial and $E_{N}/LN/K$ when is lognormal.

![Immage]

In the multi path mode, we still have the same arrival rate, so the previus explained Erlang distribution. The significant change is in the way we distribute the packets, so istead of having a random distribution deciding what channel gets occoputes, we divide the packet in $K$ equal part and send them on each channel, so the main difference is that each channel gets utilized by a factor $D + \frac{L/K}{C}$. So we previus described system still stand, but for each message every channel get's utilizzed.

![Immage]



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