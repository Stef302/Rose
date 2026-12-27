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
    n = 120
    B = [((i-1)*(j-1)) % 89 for i in 1:n, j in 1:n]
    for i in 1:n, j in 1:n
        v = 0
        for k in 1:n
            v += ((i+k-2) % 97) * B[k,j]
        end
        s = (s + v) % MOD
    end
    return (s, time_ns() - t0)
end
(s, ns) = bench()
println("RESULT:", s)
println("INTERNAL_NS:", ns)
