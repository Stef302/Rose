function bench_liste()
    n = 100000
    d = time_ns()
    l = Int[]
    for i in 1:n
        push!(l, i)
    end
    f = time_ns()
    println("RESULT:length(l)")
    println("INTERNAL_NS:$(f - d)")
end
bench_liste()