class Node:
    def __init__(self, value):
        self.value = value
        self.next = None

class LinkedList:
    def __init__(self):
        self.head = None

    def append(self, value):
        if not self.head:
            self.head = Node(value)
        else:
            current = self.head
            while current.next:
                current = current.next
            current.next = Node(value)

    def inLL(self, d):
        p = self.head
        while p is not None:
            if p.value == d:
                return True  # Element found
            p = p.next
        return False  # Element not in list

# Example usage:
ll = LinkedList()
ll.append(10)
ll.append(20)
ll.append(30)

print(ll.inLL(20))  # Should print True
print(ll.inLL(40))  # Should print False


