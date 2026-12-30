#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include "画室.hpp"
#include <chrono>
#include "故事.hpp"
#include "剪辑.inc"
#include "创作.hpp"
#include "交接.hpp"
static id<MTLDevice> gpu;
static id<MTLCommandQueue> commands;
static id<MTLLibrary> lib;
static id<MTLRenderPipelineState> skyPass,mainPass,shadowPass;
static id<MTLComputePipelineState> post,resolvePass;
static id<MTLDepthStencilState> zTest;
static id<MTLTexture> rgb,depthMap,shadowMap,noiseTex,sampleTex,accum,dest,paperA,paperB,seaTex;
static id<MTLBuffer> verts,indices,stV,stI;
static int width,height;
static void require(bool ok,NSError *err=nil){
 if(!ok){fprintf(stderr,"render: %s\n",err?err.localizedDescription.UTF8String:"required resource unavailable");exit(4);}
}
static id<MTLTexture> tex(int w,int h,MTLPixelFormat fmt,MTLTextureUsage usage,bool shared=false,bool mip=false){
 auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:mip];
 d.storageMode=shared?MTLStorageModeShared:MTLStorageModePrivate;d.usage=usage;
 return [gpu newTextureWithDescriptor:d];
}
static id<MTLRenderPipelineState> pipeline(NSString*v,NSString*f){
 auto p=[[MTLRenderPipelineDescriptor alloc]init];
 p.vertexFunction=[lib newFunctionWithName:v];p.fragmentFunction=[lib newFunctionWithName:f];
 p.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA16Float;p.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
 NSError *err=nil;auto a=[gpu newRenderPipelineStateWithDescriptor:p error:&err];require(a!=nil,err);return a;
}
static id<MTLComputePipelineState> compute(NSString*name){
 NSError *err=nil;auto a=[gpu newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];require(a!=nil,err);return a;
}
static void setup(){
 gpu=MTLCreateSystemDefaultDevice();require(gpu!=nil);commands=[gpu newCommandQueue];
 NSError *err=nil;
 auto s=[NSString stringWithContentsOfFile:@"颜料.metal" encoding:NSUTF8StringEncoding error:&err];require(s!=nil,err);
 if(width<=height)s=[@"#define PF_NARROW 1\n" stringByAppendingString:s];
 lib=[gpu newLibraryWithSource:s options:nil error:&err];require(lib!=nil,err);
 skyPass=pipeline(@"cover",@"horizon");mainPass=pipeline(@"project",@"pigment");
 auto sd=[[MTLRenderPipelineDescriptor alloc]init];
 sd.vertexFunction=[lib newFunctionWithName:@"shadowVS"];
 sd.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
 shadowPass=[gpu newRenderPipelineStateWithDescriptor:sd error:&err];require(shadowPass!=nil,err);
 shadowMap=tex(3072,3072,MTLPixelFormatDepth32Float,MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget);
 post=compute(@"glaze");resolvePass=compute(@"resolve");
 auto z=[[MTLDepthStencilDescriptor alloc]init];z.depthCompareFunction=MTLCompareFunctionLessEqual;z.depthWriteEnabled=YES;zTest=[gpu newDepthStencilStateWithDescriptor:z];
 auto r=MTLTextureUsageShaderRead,w=MTLTextureUsageShaderWrite,f=MTLTextureUsageRenderTarget;
 rgb=tex(width,height,MTLPixelFormatRGBA16Float,r|f);depthMap=tex(width,height,MTLPixelFormatDepth32Float,r|f);
 sampleTex=tex(width,height,MTLPixelFormatRGBA16Float,r|w);accum=tex(width,height,MTLPixelFormatRGBA16Float,r|w);
 dest=tex(width,height,MTLPixelFormatBGRA8Unorm,r|w,true);
 noiseTex=tex(256,256,MTLPixelFormatRGBA8Unorm,r,true);Rand ran(7);
 vector<unsigned> noise(65536);for(auto &v:noise)v=ran.bits();
 [noiseTex replaceRegion:MTLRegionMake2D(0,0,256,256) mipmapLevel:0 withBytes:noise.data() bytesPerRow:1024];
 fprintf(stderr,"%s · %dx%d\n",gpu.name.UTF8String,width,height);
}
static void copyBuf(id<MTLBuffer> __strong &buf,const void *p,NSUInteger size){
 if(!size)return;
 if(!buf||buf.length<size)buf=[gpu newBufferWithLength:size+size/3 options:MTLResourceStorageModeShared];
 require(buf!=nil);memcpy(buf.contents,p,size);
}
static Mesh bg,fg;
static const Shot *lastShot=nullptr;
static void draw(const Shot &shot,float time,float u,float frame,int idx,int samples,id<MTLTexture> canvas=nil){
 @autoreleasepool{
 Frame F(time);int sid=shot.scene;
 if(lastShot!=&shot){
  bg.clear();
  if(sid>=6) makeSet(bg,shot); else buildSet(bg,sid);
  lastShot=&shot;
  copyBuf(stV,bg.vs.data(),bg.vs.size()*sizeof(Vert));copyBuf(stI,bg.is.data(),bg.is.size()*4);
  if(!(sid==4&&canvas!=nil)&&!(sid==5&&seaTex))fprintf(stderr,"set %d / %.2fs · %zu faces\n",sid,time,bg.is.size()/3);
 }
 fg.clear();
 // Paper drawings retain their card aspect. The sea needs the actual output aspect.
 const float aspect=(canvas&&sid!=4)?16.f/9.f:float(width)/height;
 const float wide=min(1.f,sqrtf((float(width)/height)/1.30f));
 F.portrait=ease(1.f,.5625f,float(width)/height);
 if(sid==5&&shot.inPaper==3){
  const Shot& sea=*(&shot-1);
  F.u.trail={sea.zoom,sea.pan/wide,sea.tilt/wide,1.f};
 }
 if(sid==4&&canvas!=nil)F.u.trail.w=-1.f;
 if(sid>=6) direct(fg,F,shot,u); else animate(fg,F,sid);
 float zoom=shot.zoom,pan=shot.pan,tilt=shot.tilt;
 if(sid==5&&shot.inPaper==3&&time<61.92f){
  // Start with a screen-filling sphere even when a wide view of the globe was requested.
  const float reveal=ease(60.52f,61.91f,time);
  zoom=mix(1.f,shot.zoom,reveal);
  pan*=reveal;tilt*=reveal;
  F.u.spot.x*=wide*zoom;F.u.spot.y=pan;F.u.spot.z=tilt;
 }
 // On a narrow output, preserve the first view exactly until the camera clears the card.
 if(sid==1 && wide<1.f){
  const float pull=ease(0.f,1.05f,time-(time>70?73.77f:13.30f));
  F.zoom*=mix(1.f,zoom*wide,pull);
  pan*=pull;tilt*=pull;
 }else F.zoom*=zoom*wide;
 if(sid==4&&canvas!=nil) F.zoom/=1.f+.69f*ease(60.62f,61.51f,time);
 F.u.eye.w=F.zoom;
 F.u.rt.w=aspect;
 F.u.rt.xyz+=F.fw*(pan/F.zoom);
 F.u.up.xyz+=F.fw*(tilt/F.zoom);
 F.u.grade.x=shot.grade;
 if(canvas==nil){
  const float duration=(shot.end-shot.first)/float(frameRate);
  auto cross=[&](int which,int k){
   if(which<0||which==3)return;
   // Fit both sides of a wipe inside short shots. Its clock is the output timeline.
   float age=(frame-k)/frameRate*max(1.f,(which>=17?1.25f:1.60f)/duration);
   if(fabsf(age)>=.8f)return;
   const size_t firstVertex=fg.vs.size();
   if(which==1)acrossPetals(fg,F,age);
   if(which==2&&fabsf(age)<.66f)F.u.fx.z=age+1.f;
   if(which>=17)torn(fg,F,time-age,which);
   // Keep the foreground wipe attached to the lens when either shot is reframed.
   if(pan!=0||tilt!=0){
    V offset=(F.rt*pan+F.up*tilt)/F.zoom;
    for(size_t j=firstVertex;j<fg.vs.size();j++){
     Q& p=fg.vs[j].p;
     p.xyz-=offset*dot3(p.xyz-F.eye,F.fw);
    }
   }
  };
  cross(shot.inPaper,shot.first);cross(shot.outPaper,shot.end);
 }
 const int passWidth=canvas?int(canvas.width):width;
 F.u.ctl.x=1.f/passWidth;F.u.ctl.y=1.f/height;
 if(samples>=2){
  // Fixed, balanced pixel offsets. A new point for every shutter sample in the 8x master.
  const float cx[]={-.1875f,.3125f,-.4375f,.0625f,.4375f,-.0625f,.1875f,-.3125f};
  const float cy[]={-.3125f,.0625f,.1875f,.4375f,-.1875f,-.4375f,.3125f,-.0625f};
  float dx=cx[idx%8],dy=cy[idx%8];
  if(samples==4){const float x[]={-.125f,.375f,-.375f,.125f};dx=x[idx];dy=x[(idx+1)%4];}
  if(samples==2){dx=.25f-.5f*idx;dy=-dx;}
  F.u.rt.xyz+=F.fw*(dx*2/height/F.zoom);
  F.u.up.xyz+=F.fw*(dy*2/height/F.zoom);
 }
 copyBuf(verts,fg.vs.data(),fg.vs.size()*sizeof(Vert));copyBuf(indices,fg.is.data(),fg.is.size()*4);
 auto cb=[commands commandBuffer];
 float area=sid==1?10.f:sid==4?58.f:38.4f;
 float sc=sid==1?.79f:sid==0?.86f:.69f;
 float focus=sid==1?2.f:roundf((F.eye.z+21)*1536/area)*area/1536;
 if(sid==5||(sid==0&&time<3.57f))sc=0;
 if(getenv("NOSHADOW"))sc=0;
 F.u.shadow={area,sc,focus,0};
 if(sc>0){
  auto dep=[MTLRenderPassDescriptor renderPassDescriptor];dep.depthAttachment.texture=shadowMap;
  dep.depthAttachment.clearDepth=1;dep.depthAttachment.loadAction=MTLLoadActionClear;dep.depthAttachment.storeAction=MTLStoreActionStore;
  auto st=[cb renderCommandEncoderWithDescriptor:dep];
  [st setDepthStencilState:zTest];[st setRenderPipelineState:shadowPass];
  [st setVertexBytes:&F.u length:sizeof(U) atIndex:0];[st setDepthBias:.000015 slopeScale:1.7 clamp:.0006];
  if(bg.is.size()){
   [st setVertexBuffer:stV offset:0 atIndex:1];[st drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:bg.is.size() indexType:MTLIndexTypeUInt32 indexBuffer:stI indexBufferOffset:0];
  }
  if(fg.is.size()){
   [st setVertexBuffer:verts offset:0 atIndex:1];[st drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:fg.is.size() indexType:MTLIndexTypeUInt32 indexBuffer:indices indexBufferOffset:0];
  }
  [st endEncoding];
 }
 auto desc=[MTLRenderPassDescriptor renderPassDescriptor];
 desc.colorAttachments[0].texture=canvas?canvas:rgb;desc.colorAttachments[0].loadAction=MTLLoadActionDontCare;desc.colorAttachments[0].storeAction=MTLStoreActionStore;
 desc.depthAttachment.texture=passWidth==width?depthMap:tex(passWidth,height,MTLPixelFormatDepth32Float,MTLTextureUsageRenderTarget);desc.depthAttachment.clearDepth=1;desc.depthAttachment.loadAction=MTLLoadActionClear;desc.depthAttachment.storeAction=MTLStoreActionStore;
 auto r=[cb renderCommandEncoderWithDescriptor:desc];
 [r setFragmentBytes:&F.u length:sizeof(U) atIndex:0];[r setVertexBytes:&F.u length:sizeof(U) atIndex:0];[r setFragmentTexture:noiseTex atIndex:0];[r setFragmentTexture:shadowMap atIndex:2];
 id<MTLTexture> card=(sid==5&&F.u.fx.w>0?seaTex:(time>=73?paperB:paperA));[r setFragmentTexture:card?card:noiseTex atIndex:1];
 [r setRenderPipelineState:skyPass];[r drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
 [r setDepthStencilState:zTest];[r setRenderPipelineState:mainPass];
 if(bg.is.size()){
  [r setVertexBuffer:stV offset:0 atIndex:1];[r drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:bg.is.size() indexType:MTLIndexTypeUInt32 indexBuffer:stI indexBufferOffset:0];
 }
 if(fg.is.size()){
  [r setVertexBuffer:verts offset:0 atIndex:1];[r drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:fg.is.size() indexType:MTLIndexTypeUInt32 indexBuffer:indices indexBufferOffset:0];
 }
 [r endEncoding];
 // Pass ungraded colour and ink coverage between cameras. Grade only once.
 if(canvas!=nil){
  if(canvas.mipmapLevelCount>1){
   auto blit=[cb blitCommandEncoder];
   [blit generateMipmapsForTexture:canvas];[blit endEncoding];
  }
  [cb commit];[cb waitUntilCompleted];require(cb.status==MTLCommandBufferStatusCompleted,cb.error);
  return;
 }
 auto c=[cb computeCommandEncoder];[c setComputePipelineState:post];
 [c setBytes:&F.u length:sizeof(U) atIndex:0];[c setTexture:rgb atIndex:0];[c setTexture:depthMap atIndex:1];[c setTexture:noiseTex atIndex:2];[c setTexture:sampleTex atIndex:3];
 MTLSize grid=MTLSizeMake(width,height,1),tile=MTLSizeMake(16,8,1);
 [c dispatchThreads:grid threadsPerThreadgroup:tile];
 [c setComputePipelineState:resolvePass];int cnt[]={idx,samples};
 [c setBytes:cnt length:8 atIndex:0];[c setTexture:sampleTex atIndex:0];[c setTexture:accum atIndex:1];[c setTexture:dest atIndex:2];
 [c dispatchThreads:grid threadsPerThreadgroup:tile];[c endEncoding];
 [cb commit];[cb waitUntilCompleted];require(cb.status==MTLCommandBufferStatusCompleted,cb.error);
 }
}

static void renderFrame(int k,int samples, vector<unsigned>& data){
 const Shot *active=nullptr;
 for(const Shot &s:shots) if(k>=s.first&&k<s.end){active=&s;break;}
 require(active!=nullptr);
 const Shot &s=*active;
 // A painting on the child's card is a nested camera render.
 static const Shot cityCard={0,1,0,0,0,-1,-1,0,0,1,0,0};
 static const Shot worldCard={0,1,5,0,0,-1,-1,0,0,1,0,0};
 if(s.scene!=1){paperA=nil;paperB=nil;}
 if(s.scene==1){
  bool home=s.begin>70;
  if((!home&&!paperA)||(home&&!paperB)){
   // Give the physical card a full-width camera, including in portrait and square projects.
   int cardWidth=width<height*1.3f?int(ceilf(height*16.f/9.f)):width;
   auto a=tex(cardWidth,height,MTLPixelFormatRGBA16Float,MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget,false,true);
   draw(home?worldCard:cityCard,home?73.769f:13.299f,1,0,0,1,a);
   if(home)paperB=a;else paperA=a;
  }
 }
 // Keep quick retimes readable instead of tracing widely spaced shutter ghosts.
 const float speed=(s.stop-s.begin)*frameRate/(s.end-s.first);
 const float shutter=.50f/max(1.f,speed/1.35f);
 for(int i=0;i<samples;i++){
  float frame=clamp(k+((i+.5f)/samples-.5f)*shutter,float(s.first),float(s.end)-.0001f);
  float u=(frame-s.first)/(s.end-s.first);
  float time=mix(s.begin,s.stop,u);
  if(s.scene==5&&s.inPaper==3&&time<61.92f){
   const Shot& seaCard=*(&s-1); // validated ocean predecessor, including its framing
   if(!seaTex)seaTex=tex(width,height,MTLPixelFormatRGBA16Float,MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget);
   draw(seaCard,time,0,frame,i,samples,seaTex);
  }else if(seaTex)seaTex=nil;
  draw(s,time,u,frame,i,samples);
 }
 [dest getBytes:data.data() bytesPerRow:width*4 fromRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0];
 if(fwrite(data.data(),4,width*height,stdout)!=width*height)exit(3);
}
int main(int argc,char**argv){
 @autoreleasepool{
  if(argc==2&&string(argv[1])=="probe"){
   id<MTLDevice> d=MTLCreateSystemDefaultDevice();
   require(d!=nil);printf("%s\n",d.name.UTF8String);return 0;
  }
  if(argc<6||(argc<7&&string(argv[4])!="frames"))return 2;
  width=atoi(argv[1]);height=atoi(argv[2]);int samples=atoi(argv[3]);
  require(width>0&&height>0&&samples>0);
  setup();vector<unsigned> data(size_t(width)*height);
  if(string(argv[4])=="frames"){
   for(int k=5;k<argc;k++)@autoreleasepool{renderFrame(atoi(argv[k]),samples,data);}
  }else{
   int first=atoi(argv[5]),end=atoi(argv[6]);
   auto start=chrono::steady_clock::now();
   for(int k=first;k<end;k++)@autoreleasepool{
    renderFrame(k,samples,data);
    if((k-first+1)%120==0||k==end-1){
     auto secs=chrono::duration<double>(chrono::steady_clock::now()-start).count();
     fprintf(stderr,"%d/%d · %.1fs · %.2f fps\n",k-first+1,end-first,secs,(k+1-first)/secs);
    }
   }
  }
  return fflush(stdout)==0?0:3;
 }
}
