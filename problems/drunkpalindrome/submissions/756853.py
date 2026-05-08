s = input()
n = int(s)
l = len(s)
if l % 2 == 0:
    half = s[0:l//2]
    half2 = str(int(half) - 1)
    half3 = str(int(half) + 1)
    s1 = int(half + half[::-1])
    s2 = int(half2 + half2[::-1])
    s3 = int(half3 + half3[::-1])
    #print(s1, s2, s3)
    print(min(abs(s1-n), abs(s2-n), abs(s3-n)))
else:
    half = s[0:l//2+1]
    half2 = str(int(half) - 1)
    half3 = str(int(half) + 1)
    s1 = int(half + half[-2::-1])
    s2 = int(half2 + half2[-2::-1])
    s3 = int(half3 + half3[-2::-1])
    #print(s1, s2, s3)
    print(min(abs(s1-n), abs(s2-n), abs(s3-n)))