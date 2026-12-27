function bench_premiers()
    n = 100000
    d = time_ns()
    sieve = trues(n+1)
    sieve[1] = false
    for i in 2:floor(Int, sqrt(n))
        if sieve[i]
            for j in i*i:i:n
                sieve[j] = false
            end
        end
    end
    primes = findall(sieve)
    count = length(primes)
    f = time_ns()
    println("RESULT:$count")
    println("INTERNAL_NS:$(f - d)")
end
bench_premiers()