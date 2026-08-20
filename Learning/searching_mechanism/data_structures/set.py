# BASICALLY A HASHMAP WITHOUT A KEY VALUE AND ONLY A VALUE.

class Set:
    def __init__(self, size=10):
        self.size : int = size 
        self.buckets : list[list[str | int]] = [[] for _ in range(size)]

    def _hash(self, value):
        total = 0
        for char in value:
            total += ord(char)

        return total % self.size 
    

    def add(self, value):
        index = self._hash(value)
        bucket = self.buckets[index]

        for i, val in enumerate(bucket):
            if val == value:
                print(f"value {value} is a duplicate.. ignoring")
                return 
        print(f"adding {value} to bucket")
        bucket.append(value)


    def remove(self, value):
        index = self._hash(value)
        bucket = self.buckets[index]

        for i, v in enumerate(bucket):
            if v == value:
                bucket.pop(i)
                print(f"removed {value}")
                return 
        
        print(f"the value {value} doesn't exist")

    def search(self, value):
        index = self._hash(value)
        bucket = self.buckets[index]

        for i, v in enumerate(bucket):
            if v == value:
                print(f"found {value}")
                return 
            
        print(f"couldn't find value {value} in bucket")
        
    def union(self, other):
            # Everything from BOTH sets (no duplicates)
            result = Set()
            for bucket in self.buckets:
                for v in bucket:
                    result.add(v)
            for bucket in other.buckets:
                for v in bucket:
                    result.add(v)       # add() handles duplicate rejection
            return result

    def intersection(self, other):
        # Only values that appear in BOTH sets
        result = Set()
        for bucket in self.buckets:
            for v in bucket:
                if other.contains(v):
                    result.add(v)
        return result

    def difference(self, other):
        # Values in self that are NOT in other
        result = Set()
        for bucket in self.buckets:
            for v in bucket:
                if not other.contains(v):
                    result.add(v)
        return result

    def to_list(self):
        result = []
        for bucket in self.buckets:
            result.extend(bucket)
        return result

    def contains(self, value):
        index = self._hash(value)
        bucket = self.buckets[index]

        for i, v in enumerate(bucket):
            return True 
        
        return False 

a = Set()
for v in ["apple", "banana", "mango"]:
    a.add(v)

b = Set()
for v in ["mango", "grape", "apple"]:
    b.add(v)

print(a.union(b).to_list())         # apple, banana, mango, grape
print(a.intersection(b).to_list())  # apple, mango
print(a.difference(b).to_list())    # banana

a.add("apple")                      # duplicate — silently ignored