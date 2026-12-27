function bench_int_loop()
    n = 1_000_000
    s = 0
    d = time_ns()
    for i in 1:n
        s = s + i
    end
    f = time_ns()
    println("RESULT:$s")
    println("INTERNAL_NS:$(f - d)")
end
bench_int_loop()