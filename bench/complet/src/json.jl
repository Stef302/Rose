function bench_json()
    data = Dict("name" => "test", "values" => [1, 2, 3], "nested" => Dict("a" => 1))
    d = time_ns()
    # Simple JSON-like operation without external dependency
    json_str = """{"name":"test","values":[1,2,3],"nested":{"a":1}}"""
    parsed = Meta.parse(json_str)
    f = time_ns()
    println("RESULT:parsed")
    println("INTERNAL_NS:$(f - d)")
end
bench_json()