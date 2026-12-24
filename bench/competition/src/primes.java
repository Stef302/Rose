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
      boolean[] sv = new boolean[1000000+1]; java.util.Arrays.fill(sv, true); sv[0]=sv[1]=false;
      for (int i=2;i*i<=1000000;i++) if (sv[i]) for (int j=i*i;j<=1000000;j+=i) sv[j]=false;
      for (int i=2;i<=1000000;i++) if (sv[i]) s++;
    long ns=System.nanoTime()-t0;
    System.out.println("RESULT:"+s);
    System.out.println("INTERNAL_NS:"+ns);
  }
}
