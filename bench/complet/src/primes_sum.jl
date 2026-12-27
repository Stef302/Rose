function bench_primes_sum()
    n = 100000
    d = time_ns()
    sieve = trues(n+1)
    sieve[1] = false
    for i in 2:floor(Int, sqrt(n))
        if sieve[i]
            sieve[i*i: i:n: i] .= false
        end
    end
    primes = findall(sieve)
    sum_primes = sum(primes)
    f = time_ns()
    println("RESULT:$sum_primes")
    println("INTERNAL_NS:$(f - d)")
end
bench_primes_sum()