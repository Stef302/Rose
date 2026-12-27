class Bench {
  static final long MOD = 1000000007L;
  static int queens(int n) {
    boolean[] c=new boolean[n], d1=new boolean[2*n], d2=new boolean[2*n];
    return qr(0,n,c,d1,d2);
  }
  static int qr(int r,int n,boolean[] c,boolean[] d1,boolean[] d2) {
    if(r==n)return 1; int t=0;
    for(int i=0;i<n;i++) if(!c[i]&&!d1[r+i]&&!d2[r-i+n-1]) {
      c[i]=d1[r+i]=d2[r-i+n-1]=true; t+=qr(r+1,n,c,d1,d2);
      c[i]=d1[r+i]=d2[r-i+n-1]=false;
    }
    return t;
  }
  public static void main(String[] args) {
    long t0=System.nanoTime(); long s=0;
      long[] a=new long[100000]; long x=12345;
      for(int i=0;i<100000;i++){x=(x*1103515245L+12345)&0x7fffffffL;a[i]=x%MOD;}
      java.util.Arrays.sort(a);
      for(int i=0;i<100000;i++)s=(s+a[i]*(i+1))%MOD;
    long ns=System.nanoTime()-t0;
    System.out.println("RESULT:"+s);
    System.out.println("INTERNAL_NS:"+ns);
  }
}
