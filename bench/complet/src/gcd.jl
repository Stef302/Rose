function bench_gcd()
    a, b = 1989, 867
    d = time_ns()
    function gcd_euclid(a, b)
        while b != 0
            a, b = b, a % b
        end
        return a
    end
    result = gcd_euclid(a, b)
    f = time_ns()
    println("RESULT:$result")
    println("INTERNAL_NS:$(f - d)")
end
bench_gcd()