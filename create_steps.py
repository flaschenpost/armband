import math
val = 0.05

z=[]
n=[]

# x>=1
def to_ketten(x, steps):
    kette=[]
    for i in range(0,steps):
        g=math.floor(x)
        kette.append(g)
        if x-g < 0.00001:
            break
        x = 1.00/(x-g)
    return kette

def to_frac(kette):
    z=1
    n=kette.pop()
    while(kette):
        g=kette.pop()
        # print("<g=",g,", z=", z, " n=", n)
        t=n*g+z
        z=n
        n=t
        # print(">g=", g, " z=",z," n=",n)
    return[z,n]

def find_frac(x, limit):
    valid=[]
    for i in range(1,9):
        kett=to_ketten(x, i)

        frac=to_frac(kett)
        if frac[0] + frac[1] < limit:
            valid = frac
        else:
            # print("invalid=",frac)
            break
    return valid

x = 0.029
fac=1.12
step=1

auslist = []
anlist = []
while step<=64:
    valid=find_frac(x, 255)
    print("step=", step, " x=",x, " frac=", valid)
    auslist.append(valid[0])
    anlist.append(valid[1])
    # print("frac=",valid)
    # print("zahl = ", valid[1]/valid[0])
    # print("diff = ", x - valid[1]/valid[0])
    step=step+1
    x=x*fac


print("auslist = ", auslist)
print("anlist = ", anlist)
print("quot:", [an / (an+aus) for aus, an in zip(auslist,anlist)])
