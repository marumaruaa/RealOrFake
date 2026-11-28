"""Generate an original low-poly employee badge; units are centimeters.
Standalone source accessory, not fitted or attached to the game character yet.
"""
from pathlib import Path
p=Path(__file__).resolve().parent
verts=[]; faces=[]
def box(cx,cy,cz,x,y,z,mat):
    n=len(verts)+1
    verts.extend([(cx+a*x/2,cy+b*y/2,cz+c*z/2) for a,b,c in [(-1,-1,-1),(1,-1,-1),(1,1,-1),(-1,1,-1),(-1,-1,1),(1,-1,1),(1,1,1),(-1,1,1)]])
    for f in [(0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]: faces.append((mat,tuple(n+i for i in f)))
def ribbon(a,b,width):
    n=len(verts)+1
    verts.extend([(a[0]-width/2,a[1],a[2]),(a[0]+width/2,a[1],a[2]),(b[0]+width/2,b[1],b[2]),(b[0]-width/2,b[1],b[2])])
    faces.append(('Lanyard',(n,n+1,n+2,n+3)))
box(0,0,0,5.8,.22,9.0,'Holder')
box(0,-.14,0,5.25,.06,8.4,'Card')
box(0,-.19,2.9,4.6,.03,.65,'Header')
box(-1.1,-.19,.8,1.9,.03,2.4,'PhotoPlaceholder')
for z in [.9,.2,-.5]: box(1.1,-.19,z,1.65,.03,.12,'Ink')
box(0,-.19,-2.4,3.8,.03,.2,'Ink')
box(0,0,4.9,.8,.35,.9,'Clip')
ribbon((-6,0,32),(0,0,5.4),.85)
ribbon((6,0,32),(0,0,5.4),.85)
ribbon((-6,0,32),(6,0,32),.85)
lines=['# Original ROF employee badge prototype; centimeters; front is -Y','mtllib SM_ROF_EmployeeBadge.mtl']
lines += ['v %.5f %.5f %.5f'%v for v in verts]
for mat,f in faces: lines.extend(['usemtl '+mat,'f '+' '.join(map(str,f))])
(p/'SM_ROF_EmployeeBadge.obj').write_text('\n'.join(lines)+'\n')
colors={'Holder':(.025,.03,.035),'Card':(.85,.86,.83),'Header':(.06,.1,.13),'PhotoPlaceholder':(.35,.39,.42),'Ink':(.1,.12,.14),'Clip':(.35,.38,.4),'Lanyard':(.035,.04,.045)}
(p/'SM_ROF_EmployeeBadge.mtl').write_text('\n'.join('newmtl '+k+'\nKd '+' '.join(map(str,c))+'\nKs 0.08 0.08 0.08\nNs 20' for k,c in colors.items()))
print({'vertices':len(verts),'faces':len(faces),'triangles':sum(len(f)-2 for _,f in faces)})
