import math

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
        if frac[0]  < limit and frac[1] < limit:
            valid = frac
        else:
            # print("invalid=",frac)
            break
    return valid

# x = 0.007
# fac=1.0177
# steps=255
#    if(step > 195 and step<217):
#        x=x*fac
step=1
#x = 0.01
#fac=1.067
#steps=64
x=0.008
fac=1.0366
steps=128

anlist = [0]
auslist = [steps]
while step<steps-1:
    if(x >= 1):
        print("Error, x > 1!",x)
        exit(1)

    # anlist.append(math.floor(steps*x))
    # auslist.append(math.ceil(steps - steps*x))
    
    print("step=", step, " x=",x)
    valid=find_frac(x, 255)
    print("step=", step, " x=",x, " frac=", valid)
    while(valid[0] <= 25 and valid[1] <= 25):
        valid[0] *= 10
        valid[1] *= 10
    anlist.append(valid[1])
    auslist.append(valid[0]-valid[1])

    x=x*fac
    if(step <10 ):
        x=x*fac
    # if(step <20 ):
    #     x=x*fac
    step=step+1
    """
    print("frac=",valid)
    print("zahl = ", valid[1]/valid[0])
    print("diff = ", x - valid[1]/valid[0])
    step=step+1
    if(step > 70):
        x=x*fac
    if(step > 180):
        x=x*fac
    if(step > 210):
        x=x*fac
        """

auslist.append(0)
anlist.append(steps)


print("   //", len(auslist))
print("   // quot:", [an / (an+aus) for aus, an in zip(auslist,anlist)])
print("uint8_t anlist[RESOLUTION] = {",", ".join([str(x) for x in anlist]),"};")
print("uint8_t auslist[RESOLUTION] = {",", ".join([str(x) for x in auslist]),"};")
