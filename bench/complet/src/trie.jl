function bench_trie()
    words = ["hello", "world", "algorithm", "sort", "benchmark", "julia", "languages", "testing", "example", "data"]
    d = time_ns()
    # Trie simple
    trie = Dict{String, Dict{String, Any}}()
    for word in words
        node = trie
        for c in word
            if !haskey(node, c)
                node[c] = Dict{String, Any}()
            end
            node = node[c]
        end
        node["#"] = true
    end
    f = time_ns()
    println("RESULT:trie_built")
    println("INTERNAL_NS:$(f - d)")
end
bench_trie()