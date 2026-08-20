# BASICALLY A HASH MAP WHERE THE VALUES ARE A LIST .

class Multimap:
    def __init__(self, size = 10):
        self.size = size 
        self.buckets: list[list[tuple[str, list[str]]]] = [[] for _ in range(size)]

    def _hash(self, key):
        result = 0
        for char in key:
            result += ord(char)

        return result % self.size 

    def put(self, key, value):
        index = self._hash(key)
        bucket = self.buckets[index]

        for i, (k, val_list) in enumerate(bucket):
            if k == key:
                val_list.append(value)
                return 
            
        bucket.append((key, [value]))

    def get(self, key):
        index  = self._hash(key)
        bucket = self.buckets[index]

        for k, v_list in bucket:
            if k == key:
                return v_list           # returns ALL values for this key

        return []

    def remove_value(self, key, value):
        # Remove one specific value from a key's list
        index  = self._hash(key)
        bucket = self.buckets[index]

        for i, (k, v_list) in enumerate(bucket):
            if k == key:
                if value in v_list:
                    v_list.remove(value)
                if not v_list:          # list is now empty — remove the key too
                    bucket.pop(i)
                return

    def remove_key(self, key):
        # Remove the key and ALL its values
        index  = self._hash(key)
        bucket = self.buckets[index]

        for i, (k, v_list) in enumerate(bucket):
            if k == key:
                bucket.pop(i)
                return

mm = Multimap()
mm.put("team", "Mark")
mm.put("team", "Sarah")
mm.put("team", "James")
mm.put("city", "Nanyuki")

print(mm.get("team"))    # ["Mark", "Sarah", "James"]
print(mm.get("city"))    # ["Nanyuki"]

mm.remove_value("team", "Sarah")
print(mm.get("team"))    # ["Mark", "James"]