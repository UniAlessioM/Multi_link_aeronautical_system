# Objectives and KPIs

## Objective 
> Determine, by simulation, which of policies "_Single-path trasmission_" and "_Multi-path trasmission_" is better. For scenarios that vary in $N$ number of aircrafts and $K$ number of channels; since delay is critical for aeronautical communication. Policy A is better than B if its mean delay is lower, with non-overlapping confidence intervals ($95^{th}$ percentile) under stability.

## KPIs
> Rememeber by assignment *Evaluate at least the end-to-end delay of messages*
* **Mean end-to-end delay (overall and per aircraft)**  [95th percentile]
* Mean across aircrafts of the delay standard deviation [95th percentile]
* Mean throughput per aircraft                          [95th percentile]

# Modeling and evaluation

## Modeling
> Given the assumption:
> * No lost packet $\Rightarrow$ Error probability is negligeble
> * No variance in the link $\Rightarrow$ Assumed ideal channel condition and negligeble variance in distance
> * Infinite queues $\Rightarrow$ Is resenable to create a big enough physical queue to avoid drops
> * Independece between $T$ and $D$

## Evaluation

> Real-world comparison

We based our Aeronautical comunication system on the ADS-B (_Automatic Dependent Surveillance–Broadcast_) protocol, using the 1090 MHz Extended Squitter (1090ES) link that established an average physical data rate of 1 Mbps. The packet size is 112 bits, 56 of which make up the actual ADS-B message, while the remaining 56 contain other information (like the CRC bits). 
According to this standard, an aircraft in flight typically transmits 2 position messages and 2 velocity messages per second, plus identification and other less frequent data, so we assume that each aircraft send about 5 messages per seconds.
So given ideal channel condition, so comunication happen in LoS codition with low interference, we have assumed the trasmitted bit error probability as $P_b = 10^{-6}$ so considering independent between bits the probabiity of reciving a wrong message is:

$$P_{112} = 1 - (1 - 10^{-6})^{112} \approx 0.000112 \Rightarrow 0.0112\%$$

The 24-bit CRC detects all patterns of up to 5 bit errors, so the probability of an undetected error is bounded by the probability of 6 or more errors:

$$P_{Pkt:112} \approx \binom{112}{6} (10^{-6})^{6} (1-10^{-6})^{106} \approx 2.392 \cdot 10^{-27}$$

So we can assume no errors are recived, and we can omit retrassmission. Lastly it's resanable to assume that the time for a aircraft to generate a message is independent from the time required to access the channel. 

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

Following this rappresentations we whent ahead and compute the mean performance indexes, for each mode. starting from the **Single Path** where se analize each $M/G/1$ system by it self and then using a bit of common knolege we extract the values for the entire system. First thing first; let's define the service rate and the processing time for each link:

$$ \lambda = \frac{N}{K E[T]} $$

$$ \frac{1}{\mu} = E[S] = E\biggl[D + \frac{L}{C}\biggr] = E[D] + \frac{L}{C} = E[t_{s}] $$

from here we can easly obtain the _utilization_, and the SS condition:

$$\rho = \frac{\lambda}{\mu} = \frac{N E[S]}{K E[T]} < 1 \Rightarrow \frac{N}{K} < \frac{E[T]}{E[S]}$$

Because we are in a system with general processing times, if we are in a stady state we can utilize the Pollaczek and Khinchin fromula to compute the mean jobs in the system:

$$E[N] = \rho + \frac{\rho^{2} \cdot \lambda^{2} var(S)}{2(1-\rho)}$$

But the way that $S$ is defined, it's $var(S) = var(D)$. Then from here we can compute the other mean KPIs, considering that the system rispect Little's law:

$$E[N_{q}] = E[N] - \rho$$

$$E[R] = \frac{E[N]}{\overline{\lambda}} = \frac{E[N]}{\lambda}$$

$$E[W] = E[R] - E[t_{s}]$$

Form here we use a python script to compute, like described above, the mean KPIs. It's important to note that for the lognormal distribution we decided to use, has it's parameters $\mu$ and $\sigma$ chose in a way to have the same variance and mean as the exponetial distribution, following the given formulas:

$$\mu = \frac{\mu_{e}^{2}}{\sqrt{\mu_{e}^{2} + \sigma^{2}_{e}}} \\ \sigma^{2} = \ln\biggl(1 + \frac{\mu_{e}^{2}}{\sigma^{2}_{e}}\biggr)$$

Where $\mu_{e}$ is the exponetial mean, and $\sigma^{2}_{e}$ is the exponetial variance. This means that in this mode of operation they have the same values, but this does't mean that they are identical, just same performance. Given the value for a single queue, we need to multipy by $K$ the $E[N]$ and the $E[N_{q}]$ because we have $K$ queue in parallel, but the $E[R]$ and $E[W]$ stay the same beacuse the speed it's still determine by processing capacity of the fatetst queue, but beacuse they are idelical, they remain the same.

<p align="center">

| N | K | $\rho$ | $E[N]$ [msg] | $E[N_q]$ [msg] | $E[R]$ ms | $E[W]$ ms |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
|200 | **3** | 0.970667 | 95.6378 | 92.7258 | 95.6378 | 92.7258 |
|200 | **5** | 0.5824 | 6.81998 | 3.90798 | 6.81998 | 3.90798 |
|200 | **7** | 0.416 | 4.90805 | 1.99605 | 4.90805 | 1.99605 |
|200 | **9** | 0.323556 | 4.25232 | 1.34032 | 4.25232 | 1.34032 |
|150 | **3** | 0.728 | 7.80891 | 5.62491 | 10.4119 | 7.49988 |
|150 | **5** | 0.4368 | 3.81395 | 1.62995 | 5.08526 | 2.17326 |
|150 | **7** | 0.312 | 3.13706 | 0.953058 | 4.18274 | 1.27074 |
|150 | **9** | 0.242667 | 2.8574 | 0.673405 | 3.80987 | 0.897873 |
|100 | **3** | 0.485333 | 2.77722 | 1.32122 | 5.55445 | 2.64245 |
|100 | **5** | 0.2912 | 2.03161 | 0.575612 | 4.06322 | 1.15122 |
|100 | **7** | 0.208 | 1.82396 | 0.36796 | 3.64792 | 0.735919 |
|100 | **9** | 0.161778 | 1.72641 | 0.270409 | 3.45282 | 0.540819 |
|50 | **3** | 0.242667 | 0.952468 | 0.224468 | 3.80987 | 0.897873 |
|50 | **5** | 0.1456 | 0.84738 | 0.11938 | 3.38952 | 0.477521 |
|50 | **7** | 0.104 | 0.809312 | 0.0813125 | 3.23725 | 0.32525 |
|50 | **9** | 0.0808889 | 0.789653 | 0.0616528 | 3.15861 | 0.246611 |

</p>

<p align="center">

```mermaid
---
config:
    themeVariables:
        xyChart:
            plotColorPalette: '#5fa8d3, #cae9ff, #1b4965, #62b6cb'
---
xychart
    title "Response time by K (series ordered by N: 200, 150, 100, 50)"
    x-axis "K" [3, 5, 7, 9]
    y-axis "Response time (ms) log scale" 0 --> 4.56057
    bar [4.56057, 1.91986, 1.59088, 1.44746]
    bar [2.34295, 1.62635, 1.43097, 1.3376]
    bar [1.7146, 1.40198, 1.29416, 1.23919]
    bar [1.3376, 1.22069, 1.17472, 1.15013]
```
</p>


What stated above still remains true for the the indiviual queues, but those indicators no longer rappresent the mean performance indicators of a message, but those of a single pice trow the channel. But we still can say something about the system, it's some what inuitive that the mean reponse time is:

$$ E[R] = E[\max_{i \in K}(W_{i} + S_{i})]$$

it's kinda impossible to compute this value, but we can give an extimate:

$$ E[\max_{i \in K}(S_{i})] \leq E[R] \leq E[\max_{i \in K}(S_{i})] + E[\max_{i \in K}(W_{i})] \leq E[\max_{i \in K}(S_{i})] + K E[W]$$

The lower bound, when there is no queue, will be the pice of the message that takes the longest to process. The upper bound we defing applaying matematical rules, the max of the sum is lower then the sum of the maxes, then because $W_{i} \geq 0$ then their max isn't grater than therir sum, appling then the $E[\cdot]$ operator we get what's in the equation.

the same can't be said for $\displaystyle E[\max_{i \in K}(S_{i})]$ where instead we use more precise route, beacuse the $S_{i}$ are independet, so we can compute it exacly (or almost as we be explained). Let's call $\displaystyle M = \max_{i \in K}(D_{i})$ then $E[S] = \frac{L}{KC} + E[M]$ where:

$$ E[M] = \int^{\infty}_{0} P(M > x) dx = \int^{\infty}_{0} 1 - P(M \leq x) dx$$

So we need to find the CDF of $K$ iid RVs, so we get that:

$$P(M \leq x) = F_{D_{1}}(x) \times \dots \times F_{D_{k}}(x) = F_{D}(x)^{K}$$

Obtaining the following:

$$ E[M] = \int^{\infty}_{0} 1 - F_{D}(x)^{K} dx $$

Here we have to analize the two distribution separtly, beacuse we get two different restlts.

* **Exponetial distribution**: given the $F_{D}(x) = 1 - e^{-\lambda x}$ we get the following integral:

    $$ \int^{\infty}_{0} 1-(1-e^{-\lambda x})^{K} $$

    Applying a variabile change: 

    $$ u = 1 - e^{-\lambda x} \Rightarrow du = \lambda e^{-\lambda x} dx \Rightarrow dx = \frac{du}{\lambda(1-u)}$$

    So we get:

    $$ \frac{1}{\lambda} \int_{0}^{1} \frac{1-u^{K}}{1-u} du = \frac{1}{\lambda}\sum_{i=1}^{K} \frac{1}{i}$$

    so all thogheter we get:

    $$E[\max_{i \in K}(S_{i})] = \frac{L}{KC} + E[D] \sum_{i=1}^{K} \frac{1}{i}$$

* **Lognormal distribution**: Known that the $\Phi\bigl(\frac{\ln(x) - \mu}{\sigma}\bigr)$ so the integral becomes:

    $$ \int_{0}^{+\infty} 1 - \Phi\biggl(\frac{\ln(x) - \mu}{\sigma}\biggr)^{K} dx$$

    This has no close solution, so we need it to compute numericaly, in this form thow is numericaly instable, so we need to apply some operations. As before we consider a variabile change: $\frac{\ln(x) - \mu}{\sigma} = z$, so $dx = \sigma e^{\mu + \sigma z}dz$, the integral becomes:

    $$ \int_{-\infty}^{+\infty} (1 - \Phi(z)^{K}) \sigma e^{\mu + \sigma z} dz$$

    Here we can apply the _integration by parts_ to obtain:

    $$ \int_{-\infty}^{+\infty} (1 - \Phi(z)^{K}) \sigma e^{\mu + \sigma z} dz = (1-\Phi(z)^{K})e^{\mu+\sigma z} \biggr|_{-\infty}^{\infty} - \int_{-\infty}^{\infty}-K f_{x}(z) \Phi(z)^{K-1} e^{\mu+\sigma z} dz$$

    Given that for $+\infty$ the $f(x) = 1 - \Phi(z)^{K} \to 0$ and for $-\infty$ the $g(x) = e^{\mu + \sigma z} \to 0$ the first therm is removable. so we obtain

    $$ e^{\mu} \int_{-\infty}^{\infty}K f_{x}(z) \Phi(z)^{K-1} e^{\sigma z} dz$$

    So in this case we obtain:

    $$ E[\max_{i \in K}(S_{i})] = \frac{L}{KC} + e^{\mu} \int_{-\infty}^{\infty}K f_{x}(z) \Phi(z)^{K-1} e^{\sigma z} dz$$

Still what we obtain is an approximation of the $E[R]$, what we can do to find a resable aprox is to consider the queues independ, getting this approximation:

$$ E[R] \approx E[\max_{i \in K}(S_{i})] + E[W] \sum_{i=1}^{K} \frac{1}{i} $$

And from here we can compute all the remaing KPIs following the equations:

$$ E[W] = E[R] - E[\max_{i \in K}(S_{i})] $$

$$ E[N] = E[R] \cdot \lambda $$

$$ E[N_{q}] = E[N] - \rho $$

where $\displaystyle \rho = \frac{\lambda}{\mu} = \frac{N E[S]}{E[T]}$. Following what described above we computed the following data:

***data***

We can see that the two system have drammaticly difference utilization and performance, this is strange but with a few computation we can easly explain it. firstly we take the stability condition for both system:

$$ \rho_{Sp} = \frac{N E[S]}{K E[T]} < 1 \\ \rho_{Mp} = \frac{N E[S]}{E[T]} < 1$$

Give the fact that we find a exact value of $E[T]$ and that in a real world application isn't uncommon to requrire a specific updata frequency, we want to find the maximum tollerated average $E[D]$ to ensure that the system is stable. To achive this we also make someother assumption on the remaning paramiter, outherwise we will have to much range of freedom and it will be hard to find what we want. We immagine that, the number of plane that our system has to serve is not negotiable, if we have a squad of 200 planes we need to serve them, we can't remove planes because of the protocol; we consider the message lenght the one from the ADS-B protocol and same with the $C$. Give this we can define $E[D]$ in function of $K$ and the two fraction $\alpha$ and $\beta$

$$ \rho_{Sp} < 1 \Rightarrow E[D] < K \frac{E[T]}{N} - \frac{L}{C} = K \alpha - \beta$$

$$ \rho_{Mp} < 1 \Rightarrow E[D] < \frac{E[T]}{N} - \frac{L}{KC} = \alpha - \frac{\beta}{K}$$

So we clearly see that in the single path sistem the maximum stable $E[D]$ grows linerly with $K$, instead in the muti path, it grow by a factor of $\frac{1}{K}$ saturating at $\alpha$, so increasing the number of channel is more usefull in the single path than in the multi path. But we can go a step foward: by equaling the two maxes we can find the point in witch they are equal. 

$$K \alpha - \beta = \alpha - \frac{\beta}{K} $$

Solving the equation give us two solutions, one is obius $K=1$ where the two modes work identicaly, the other is more intersting $K = \frac{\beta}{\alpha}$, so considering that $\alpha, \beta > 0$ in order to have a realistic system, putting one or more values to $0$ isn't usefull (a system that trasmit packet with lenght 0 is real), se can study what happens when the division of $\frac{\beta}{\alpha}$ changes:

<p align="center">
    <img src="img/Plot.png" alt="Figure: Single-Path" height="300">
</p>
<p align="center">
    <b> Graph for fraction equal to 1 </b>
</p>

<p align="center">
    <img src="img/PlotL.png" alt="Figure: Single-Path" height="300">
</p>
<p align="center">
    <b> Graph for fraction lower then 1 </b>
</p>

<p align="center">
    <img src="img/PlotG.png" alt="Figure: Single-Path" height="300">
</p>
<p align="center">
    <b> Graph for fraction grater than 1 </b>
</p>

Taken this graph and and the real world constraint ($E[D] \geq 0$ & $K \in \mathbb{Z} \geq 1$), we can see that when $\frac{\beta}{\alpha} \geq 1$ the single path is always better in the domain, when its lover than 1 the multi path system beat the single path, but only when we are between $K=\frac{\beta}{\alpha}$ and $K=1$ but thats not in domain. 

For any $K>1$ and $E[D]>0$, multi-path transmission loads each link more than single-path transmission. Its stability region is therefore smaller, and it saturates first.

So in our experiment we defined the delay in order to saturate the multipath system, obtaning the above data.

# Defining factors

## Factors
* N : Aircraft Number $\{50,100,150,200\}$
* K : Channels, $\{2,4,8\}$

## Parameters
* L : Packet Size $\{112 bit\}$
* T : Inter Packet Time $\{0.2s\}$
* C : Data Link Bandwidth $\{1 Mbit/s\}$
* D : Overhead Delay $\{2.8ms\}$

# Implementation and verification

# Calibration

# Design of experiment

# Running Simulation

# Data Analysis