function bench_startup()
    d = time_ns()
    f = time_ns()
    println("RESULT:0")
    println("INTERNAL_NS:$(f - d)")
end
bench_startup()