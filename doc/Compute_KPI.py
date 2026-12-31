import math
import numpy as np
from scipy.integrate import quad
from scipy.stats import norm

# Parameters

L = 112
T = 200
D = 2.8
C = 1000

# Helper function

def utilization(lambda_coef, average_responsetime):
    return lambda_coef * average_responsetime

# E[N] under Pollaczek and Khinchin
def mean_number_jobs_PK(lambda_coef, average_responsetime, variance_responsetime):
    rho = utilization(lambda_coef, average_responsetime)
    return rho + ((rho**2 + lambda_coef**2 * variance_responsetime)/ (2 * (1 - rho)))

# E[N_q] = E[N] - rho
def mean_number_jobs_queue(mean_jobs, lambda_coef, average_responsetime):
    return mean_jobs - utilization(lambda_coef, average_responsetime)

# E[R] = E[N]/lambda
def mean_response_time(mean_jobs, lambda_coef):
    return mean_jobs/lambda_coef

# E[W] = E[R] - E[S]
def mean_waiting_time(mean_response, average_responsetime):
    return mean_response - average_responsetime

def H_k(K):
    return sum(1/k for k in range(1, K+1))

def expected_max(K, L, C, mu, sigma):
    def integrand(z):
        return np.exp(np.log(K) + norm.logpdf(z) + (K - 1) * norm.logcdf(z)
                      + mu + sigma * z)

    integral, _ = quad(integrand, -np.inf, np.inf)
    return L / (K * C) + integral

# Testing values

N = {50,100,150}
K = {3,5,7,9}
n_values = sorted(N, reverse=True)
k_values = sorted(K)

def compute_single_path_exponential(n, k):
    l = n / (k * T)
    avg_res = D + L/C
    var_res = D**2

    util = utilization(l, avg_res)
    average_job_num = mean_number_jobs_PK(l, avg_res, var_res)
    average_job_queue = mean_number_jobs_queue(average_job_num, l, avg_res)
    average_response_time = mean_response_time(average_job_num, l)
    average_waiting_time = mean_waiting_time(average_response_time, avg_res)
    return util, (average_job_num*k), (average_job_queue*k), average_response_time, average_waiting_time

def compute_single_path_lognormal(n, k):
    l = n / (k * T)          
    avg_res = D + L/C      
    var_res = D**2           

    util = utilization(l, avg_res)
    average_job_num = mean_number_jobs_PK(l, avg_res, var_res)
    average_job_queue = mean_number_jobs_queue(average_job_num, l, avg_res)
    average_response_time = mean_response_time(average_job_num, l)
    average_waiting_time = mean_waiting_time(average_response_time, avg_res)
    return util, (average_job_num*k), (average_job_queue*k), average_response_time, average_waiting_time 

def compute_multi_path_exponential(n,k):
    # single queue metrics
    l = n / T
    h = H_k(k)
    avg_res = D + L/(k*C)
    var_res = D**2
    average_fragment_num = mean_number_jobs_PK(l, avg_res, var_res)
    average_fragment_response_time = mean_response_time(average_fragment_num, l)
    average_fragment_waiting_time = mean_waiting_time(average_fragment_response_time, avg_res)

    average_max_service_time = L/(k*C) + (h * D)
    
    average_msg_response_time = average_max_service_time + (h * average_fragment_waiting_time)
    average_msg_waiting_time = mean_waiting_time(average_msg_response_time, average_max_service_time)
    average_msg_num = average_msg_response_time * l
    average_msg_queue = mean_number_jobs_queue(average_msg_num, l, avg_res)
    msg_util = utilization(l, avg_res)
    return msg_util, average_msg_num, average_msg_queue, average_msg_response_time, average_msg_waiting_time


def compute_multi_path_lognormal(n,k) :
    l = n / T
    h = H_k(k)
    avg_res = D + L/(k*C)
    var_res = D**2
    average_fragment_num = mean_number_jobs_PK(l, avg_res, var_res)
    average_fragment_response_time = mean_response_time(average_fragment_num, l)
    average_fragment_waiting_time = mean_waiting_time(average_fragment_response_time, avg_res)

    sigma = math.sqrt(math.log(2))
    mu = math.log(D) - sigma**2 / 2
    average_max_service_time = expected_max(k, L, C, mu, sigma)

    average_msg_response_time = average_max_service_time + (h * average_fragment_waiting_time)
    average_msg_waiting_time = mean_waiting_time(average_msg_response_time, average_max_service_time)
    average_msg_num = average_msg_response_time * l
    average_msg_queue = mean_number_jobs_queue(average_msg_num, l, avg_res)
    msg_util = utilization(l, avg_res)
    return msg_util, average_msg_num, average_msg_queue, average_msg_response_time, average_msg_waiting_time


def gen(i, j, computation, response_times=()):
    if i >= len(n_values):
        return "", "", 0

    n = n_values[i]
    k = k_values[j]
    rho, en, eq, er, ew = computation(n, k);
    table_row = (
        f"|{n} | **{k}** | {rho:.6g} | {en:.6g} | "
        f"{eq:.6g} | {er:.6g} | {ew:.6g} |"
    )
    #er = math.log(er) # for log scale
    row_response_times = (*response_times, er)

    if j + 1 < len(k_values):
        table_tail, bar_rows, max_response_time = gen(
            i, j + 1, computation, row_response_times
        )
        return f"{table_row}\n{table_tail}", bar_rows, max(er, max_response_time)

    bar_row = f"    bar [{', '.join(f'{value:.6g}' for value in row_response_times)}]"
    table_tail, bar_tail, max_response_time = gen(i + 1, 0, computation)
    return (
        f"{table_row}\n{table_tail}",
        f"{bar_row}\n{bar_tail}",
        max(er, max_response_time),
    )


def results(table_rows, bar_rows, max_response_time):
    print("| N | K | $\\rho$ | $E[N]$ [msg] | $E[N_q]$ [msg] | $E[R]$ ms | $E[W]$ ms |")
    print("| ---: | ---: | ---: | ---: | ---: | ---: | ---: |")
    print(table_rows)
    print("```mermaid")
    print("---")
    print("config:")
    print("  themeVariables:")
    print("    xyChart:")
    print("      plotColorPalette: '#5fa8d3, #cae9ff, #1b4965, #62b6cb'")
    print("---")
    print("xychart")
    print(f'    title "Response time by K (series ordered by N: {", ".join(map(str, n_values))})"')
    print(f'    x-axis "K" [{", ".join(map(str, k_values))}]')
    print(f'    y-axis "Response time (ms) log scale" 0 --> {max_response_time:.6g}')
    print(bar_rows)
    print("```")

table_rows, bar_rows, max_response_time = gen(0, 0, compute_single_path_exponential)
results(table_rows, bar_rows, max_response_time)

table_rows, bar_rows, max_response_time = gen(0, 0, compute_single_path_lognormal)
results(table_rows, bar_rows, max_response_time)

table_rows, bar_rows, max_response_time = gen(0, 0, compute_multi_path_exponential)
results(table_rows, bar_rows, max_response_time)

table_rows, bar_rows, max_response_time = gen(0, 0, compute_multi_path_lognormal)
results(table_rows, bar_rows, max_response_time)
