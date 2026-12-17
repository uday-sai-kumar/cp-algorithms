"""Find all maximal odd-center and even-gap palindrome radii in linear time."""


def palindrome_radii(text: str) -> tuple[list[int], list[int]]:
    n = len(text)
    odd, even = [0] * n, [0] * n
    left = right = 0
    for i in range(n):
        radius = min(right - i, odd[left + right - 1 - i]) if i < right else 1
        while radius <= i and i + radius < n and text[i - radius] == text[i + radius]:
            radius += 1
        odd[i] = radius
        if i + radius > right:
            left, right = i - radius + 1, i + radius

    left = right = 0
    for i in range(n):
        radius = min(right - i, even[left + right - i]) if i < right else 0
        while radius < i and i + radius < n and text[i - radius - 1] == text[i + radius]:
            radius += 1
        even[i] = radius
        if i + radius > right:
            left, right = i - radius, i + radius
    return odd, even
