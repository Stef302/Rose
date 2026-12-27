function bench_rationnel()
    n = 1000
    d = time_ns()
    s = 0//1
    for i in 1:n
        s = s + 1//i
    end
    f = time_ns()
    println("RESULT:$s")
    println("INTERNAL_NS:$(f - d)")
end
bench_rationnel()