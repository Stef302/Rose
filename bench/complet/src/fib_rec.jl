function bench_fib_rec()
    n = 35
    d = time_ns()
    function fib(n)
        if n <= 2
            return 1
        end
        return fib(n-1) + fib(n-2)
    end
    result = fib(n)
    f = time_ns()
    println("RESULT:$result")
    println("INTERNAL_NS:$(f - d)")
end
bench_fib_rec()