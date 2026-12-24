// Node smoke test for a built engine: loads drawingfile.js + drawingfile.wasm the way the sdkjs viewer does,
// opens each PDF, prints the page count and renders page 1 (pixel checksum).
// usage: node smoke-test.js <engine_dir> <pdf>...
const fs=require('fs'),path=require('path'),crypto=require('crypto');
const dir=path.resolve(process.argv[2]);
global.window=global; global.self=global;
global.navigator={userAgent:'node'}; global.location={protocol:'file:',href:'file:///x'};
global.AscViewer={baseUrl:dir+'/'};
const origFetch=global.fetch;
global.fetch=(u)=>{const b=fs.readFileSync(path.join(dir,'drawingfile.wasm'));return Promise.resolve(new Response(b,{headers:{'Content-Type':'application/wasm'}}));};
global.XMLHttpRequest=undefined;
let MEM=null;
for(const k of ['instantiate','instantiateStreaming']){const o=WebAssembly[k];WebAssembly[k]=async function(...a){const r=await o.apply(this,a);const inst=r.instance||r;for(const v of Object.values(inst.exports))if(v instanceof WebAssembly.Memory)MEM=v;return r;};}
const ready=new Promise((res,rej)=>{AscViewer.onLoadModule=res;setTimeout(()=>rej(new Error('timeout module load')),60000)});
(0,eval)(fs.readFileSync(path.join(dir,'drawingfile.js'),'utf8'));
ready.then(()=>{
  console.log('module loaded from',dir);
  for(const f of process.argv.slice(3)){
    try{
      const file=new AscViewer.CDrawingFile();
      const buf=fs.readFileSync(f); const ab=buf.buffer.slice(buf.byteOffset,buf.byteOffset+buf.length);
      const err=file.loadFromData(ab);
      const pages=file.getPages();
      let out=path.basename(f).slice(0,40)+' err='+err+' type='+file.getType()+' pages='+pages.length;
      if(!err&&pages.length){
        const p=pages[0]; const w=Math.max(1,Math.round(p.W*96/p.Dpi||800)),h=Math.max(1,Math.round(p.H*96/p.Dpi||1000));
        const ptr=file._getPixmap(p.originIndex!==undefined?p.originIndex:0,w,h,0xFFFFFF);
        
        out+=' page1='+w+'x'+h+' ptr='+(ptr?'ok':'null');
        if(ptr){const px=new Uint8Array(MEM.buffer,ptr,w*h*4);let nz=0;for(let i=0;i<px.length;i+=4)if(px[i]!=255||px[i+1]!=255||px[i+2]!=255)nz++;out+=' nonwhite='+nz+' sha='+crypto.createHash('sha1').update(px).digest('hex').slice(0,10);}
      }
      console.log(out); file.close();
    }catch(e){console.log('EXC',f,e&&e.message||e)}
  }
}).catch(e=>{console.log('FAIL',e.stack||e);process.exit(1)});
