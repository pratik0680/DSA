def naiveStringMatching(text, pattern):
    n = len(text)
    m = len(pattern)
    indices = []

    # Transver the text from 0 to n-m
    for i in range(n-m+1):
        match = True
        # check for pattern at position i
        for j in range(m):
            if text[i+j] != pattern[j]:
                match = False
                break

        if match:
            indices.append(i)

    return indices

# Example usage
text = "banana"
pattern = "ana"

result = naiveStringMatching(text,pattern)
print(f"Pattern found at indices : {result}")
