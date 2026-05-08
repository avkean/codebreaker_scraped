N=int(input())
minutes=N%60
if N<60:
    minutes=N
if minutes<10:
    minutes=str(minutes)
    minutes=("0"+minutes)
minutes=str(minutes)
hours=N//60
if hours>=24:
    hours=hours%24
if hours<10:
    hours=str(hours)
    hours=("0"+hours)
hours=str(hours)
print(hours+minutes)