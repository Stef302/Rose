function bench_factorial()
    n = 20000
    d = time_ns()
    f = 1
    for i in 2:n
        f = f * i
    end
    f = time_ns()
    println("RESULT:$f")
    println("INTERNAL_NS:$(f - d)")
end
bench_factorial()