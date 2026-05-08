input()
message1 = input().split()
message2 = input().split()

search_string = "," + ",".join(message1 + message1) + ","
target_string = "," + ",".join(message2) + ","

if target_string in search_string:
    print("YES")
else:
    print("NO")