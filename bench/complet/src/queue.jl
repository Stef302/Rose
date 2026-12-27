function bench_queue()
    using Pkg
    Pkg.add("DataStructures")
    n = 10000
    d = time_ns()
    using DataStructures
    q = Queue{Int}()
    for i in 1:n
        push!(q, i)
    end
    for i in 1:n
        pop!(q)
    end
    f = time_ns()
    println("RESULT:done")
    println("INTERNAL_NS:$(f - d)")
end
bench_queue()