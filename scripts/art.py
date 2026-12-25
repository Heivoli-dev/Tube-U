"""Generate read-only pixel data for the console and the desktop preview."""
from PIL import Image,ImageFont,ImageDraw
out=open('include/art.h','w')
def array(name,data):
    print('static const unsigned char '+name+'[]={',file=out)
    for i in range(0,len(data),32):
        print(','.join(map(str,data[i:i+32]))+',',file=out)
    print('};',file=out)
masks=bytearray()
width=[]
for size in [14,16,17,18,19,20,22,24,26]:
    font=ImageFont.load_default(size=size)
    mask=Image.new('L',(32,36*95))
    draw=ImageDraw.Draw(mask)
    for i in range(95):
        c=chr(32+i)
        width.append(round(font.getlength(c))+1)
        draw.text((0,i*36+round(size*1.05)),c,font=font,anchor='ls',fill=255)
    masks.extend(mask.tobytes())
array('glyphs',masks); array('adv',width)
for i,id in enumerate(['aqz-KE-bpKQ','eRsGyueVLvQ','R6MlUcmOul8']):
    img=Image.open('assets/'+id+'.jpg').convert('RGB')
    array('film'+str(i),img.resize((212,119),Image.Resampling.LANCZOS).tobytes())
