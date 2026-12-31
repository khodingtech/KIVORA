// Documentation only. Mirror the native drawing primitives with SVG.
static void printText(W *s){
 for(;*s;s++){
  if(*s=='<')printf("&lt;");else if(*s=='>')printf("&gt;");else if(*s=='&')printf("&amp;");else printf("&#%u;",*s);
 }
}
static void fill(int x,int y,int w,int h,U color){
 printf("<rect x='%d' y='%d' width='%d' height='%d' fill='#%06x'/>\n",x,y,w,h,color);
}
static void brand(int x,int y,int size){
 printf("<image x='%d' y='%d' width='%d' height='%d' xlink:href='data:image/png;base64,",x,y,size,size);
 FILE *f=fopen("out/icon.b64","r");assert(f);
 int c;while((c=fgetc(f))!=EOF)putchar(c);
 fclose(f);puts("'/>");
}
static void label(int x,int y,int w,int h,int style,W *s){
 int size[]={14,17,29,16,17};
 printf("<text x='%d' y='%d' text-anchor='%s' font-size='%d' font-weight='%d' font-family='%s' fill='#251e32'>",x+(style==4?w/2:0),y+h/2+size[style]/3,style==4?"middle":"start",size[style],style==3?400:700,style==2||style==3?"Liberation Sans":"DejaVu Sans Mono");
 printText(s);puts("</text>");
}
