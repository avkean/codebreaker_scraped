i = int(input(""))
def itd(n):
    return [int(d) for d in str(n)]
def dti(digits):
    return int(''.join(str(d) for d in digits))
def palindromise(digits):
	for i in range(len(digits)-(len(digits)//2),len(digits)):
		digits[i]=digits[len(digits)-1-i]
	return digits
def half(digits):
    l=[]
    for i in range(len(digits)-(len(digits)//2)):
        l.append(digits[i])
    return l
def d(digits, even):
    if even:
        r=len(digits)
        for i in range(r):
            digits.append(digits[r-1-i])
        return digits
    else:
        r=len(digits)
        for i in range(1,r):
            digits.append(digits[r-1-i])
        return digits

yes = dti(palindromise(itd(i)))
if len(str(i))%2==0:
    even=True
else:
    even=False
if yes==i:
	print(0)
elif yes<i:
    indeed=dti(half(itd(i)))+1
    no=dti(d(itd(indeed),even))
    print(min(abs(i-yes),abs(i-no)))
else:
    indeed=dti(half(itd(i)))-1
    no=dti(d(itd(indeed),even))
    print(min(abs(i-yes),abs(i-no)))