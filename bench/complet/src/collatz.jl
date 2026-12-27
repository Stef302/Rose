function bench_collatz()
    function collatz_len(n)
        memo = Dict{Int,Int}()
        memo[1] = 1
        function len(n)
            if haskey(memo, n)
                return memo[n]
            end
            if n % 2 == 0
                memo[n] = 1 + len(n ÷ 2)
            else
                memo[n] = 1 + len(3*n + 1)
            end
            return memo[n]
        end
        max_len = 0
        max_num = 0
        for i in 1:100000
            l = len(i)
            if l > max_len
                max_len = l
                max_num = i
            end
        end
        f = time_ns()
        println("RESULT:$max_num")
        println("INTERNAL_NS:$(f - d)")
    end
    collatz_len(100000)
end
bench_collatz()