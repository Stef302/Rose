const MOD = Int64(1000000007)
function queens_rec(r::Int, n::Int, cols, d1, d2)::Int
    if r == n return 1 end
    cpt = 0
    for c in 0:n-1
        if !cols[c+1] && !d1[r+c+1] && !d2[r-c+n+1]
            cols[c+1] = d1[r+c+1] = d2[r-c+n+1] = true
            cpt += queens_rec(r+1, n, cols, d1, d2)
            cols[c+1] = d1[r+c+1] = d2[r-c+n+1] = false
        end
    end
    return cpt
end
function queens(n::Int)::Int
    return queens_rec(0, n, falses(n), falses(2n+1), falses(2n+1))
end
function bench()
    t0 = time_ns()
    s = Int64(0)
    a = Vector{Int64}(undef, 100000)
    x = Int64(12345)
    for i in 1:100000
        x = (x * 1103515245 + 12345) & 0x7fffffff
        a[i] = x % MOD
    end
    sort!(a)
    for i in 1:100000
        s = (s + a[i]*i) % MOD
    end
    return (s, time_ns() - t0)
end
(s, ns) = bench()
println("RESULT:", s)
println("INTERNAL_NS:", ns)
