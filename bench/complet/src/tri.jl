function bench_tri()
    n = 5000
    d = time_ns()
    t = triu(ones(Int, n, n))
    s = sum(t)
    f = time_ns()
    println("RESULT:$s")
    println("INTERNAL_NS:$(f - d)")
end
bench_tri()