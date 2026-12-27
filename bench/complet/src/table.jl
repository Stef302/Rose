function bench_table()
    n = 10000
    d = time_ns()
    t = Dict()
    for i in 1:n
        t[i] = i * i
    end
    f = time_ns()
    println("RESULT:keys(t)")
    println("INTERNAL_NS:$(f - d)")
end
bench_table()