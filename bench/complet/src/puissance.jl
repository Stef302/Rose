function bench_puissance()
    base, exp = 2, 30
    d = time_ns()
    result = 1
    for i in 1:exp
        result = result * base
    end
    f = time_ns()
    println("RESULT:$result")
    println("INTERNAL_NS:$(f - d)")
end
bench_puissance()