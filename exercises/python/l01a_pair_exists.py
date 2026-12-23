def pair_exists(nums: list[int], target: int) -> bool:
    raise NotImplementedError

def tests():
    assert pair_exists([2, 7, 11, 15], 9) == True
    assert pair_exists([3, 1], 6) == False
    assert pair_exists([3, 3], 6) == True
    assert pair_exists([], 0) == False
    assert pair_exists([-4, 1, 9, 4], 0) == True

if __name__ == "__main__":
    tests()
    print("ok")
