// Windows icon, uncompressed BGRA DIBs at several scales.
const fs=require("fs");
const sizes=[16,24,32,48,64,96,128,256];
const buf=Buffer.alloc(6+16*sizes.length);
buf.writeUInt16LE(1,2);
buf.writeUInt16LE(sizes.length,4);
const parts=[buf];
let offset=buf.length;
for(const [index,n] of sizes.entries()){
  let start=6+index*16;
  let b=Buffer.alloc(40+n*n*4+n*4*Math.ceil(n/32));
  buf[start]=buf[start+1]=n%256;
  buf.writeUInt16LE(1,start+4); buf.writeUInt16LE(32,start+6);
  buf.writeUInt32LE(b.length,start+8); buf.writeUInt32LE(offset,start+12);
  b.writeUInt32LE(40,0); b.writeUInt32LE(n,4);b.writeUInt32LE(n*2,8);
  b.writeUInt16LE(1,12);b.writeUInt16LE(32,14);
  for(let j=0;j<n;j++)for(let i=0;i<n;i++){
    let sum=[0,0,0,0];
    const k=6;
    for(let u=0;u<k;u++)for(let v=0;v<k;v++){
      const x=Math.abs(((i+(u+.5)/k)/n-.5)*56), y=((j+(v+.5)/k)/n-.5)*56;
      if(Math.hypot(Math.max(0,x-15),Math.max(0,Math.abs(y)-15))>12)continue;
      let rgb=[25,21,41],h=y+15;
      if(h>=0 && h<35-1.75*x && h>18-1.8*x)rgb=[180,154,255];
      if(h>=0 && h<11-1.83*x)rgb=[251,248,255];
      for(let m=0;m<3;m++)sum[m]+=rgb[m];sum[3]++;
    }
    const p=40+((n-1-j)*n+i)*4;
    for(let m=0;m<3;m++)b[p+m]=Math.round(sum[2-m]/Math.max(1,sum[3]));
    b[p+3]=Math.round(255*sum[3]/(k*k));
  }
  parts.push(b);offset+=b.length;
}
fs.writeFileSync("vetor.ico",Buffer.concat(parts));
