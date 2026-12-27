function bench_chaine()
    n = 10000
    d = time_ns()
    s = ""
    for i in 1:n
        s = s * string(i)
    end
    f = time_ns()
    println("RESULT:length(s)")
    println("INTERNAL_NS:$(f - d)")
end
bench_chaine()