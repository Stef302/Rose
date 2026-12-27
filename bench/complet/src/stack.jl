function bench_stack()
    n = 10000
    d = time_ns()
    s = []
    for i in 1:n
        push!(s, i)
    end
    for i in 1:n
        pop!(s)
    end
    f = time_ns()
    println("RESULT:done")
    println("INTERNAL_NS:$(f - d)")
end
bench_stack()