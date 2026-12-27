function bench_fib_iter()
    n = 40000
    d = time_ns()
    a, b = 0, 1
    for i in 1:n
        a, b = b, a + b
    end
    f = time_ns()
    println("RESULT:$a")
    println("INTERNAL_NS:$(f - d)")
end
bench_fib_iter()