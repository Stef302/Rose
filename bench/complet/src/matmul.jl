function bench_matmul()
    n = 500
    d = time_ns()
    A = rand(n, n)
    B = rand(n, n)
    C = A * B
    f = time_ns()
    println("RESULT:done")
    println("INTERNAL_NS:$(f - d)")
end
bench_matmul()