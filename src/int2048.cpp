#include "include/int2048.h"
#include <string>
#include <vector>

namespace sjtu {
  int2048::int2048()
  {
    sign = 1;
    digits.clear();
    digits.push_back(0);
  }
  int2048::int2048(long long x)
  {
    digits.clear();
    sign = 1;
    unsigned long long tmp = x;
    if(x < 0)
    {
      sign = 0;
      tmp = -(unsigned long long)x;//防止long long 溢出
      //x = -x;
    }
    if(tmp == 0)
    {
      digits.push_back(0);
      return;
    }
    while(tmp)
    {
      digits.push_back(tmp % base);
      tmp /= base;
    }
  }
  int2048::int2048(const std::string &s)
  {
    read(s);
  }
  int2048::int2048(const int2048 &A)
  {
    sign = A.sign;
    digits = A.digits;
  }

  void int2048::read(const std::string &s)
  {
    if(s.empty())
    {
      return;
    }
    digits.clear();
    int st = 0;
    if(s[0] == '-')
    {
      sign = 0;
      st++;
    }
    else{
        sign = 1;
    }
    for(int i = s.size() - 1; i >= st; i -= 9)
    {
        int num = 0;
        int start = i - 8;
        if(start < st)
        {
            start = st;
        }
        for(int j = start; j <= i; j++)
        {
            num *= 10;
            num += s[j] - '0';
        }
        digits.push_back(num);
    }
    popzero();
  }
  void int2048::print()
  {
    popzero();
    if(sign == 0)
    {
      std::cout << "-";
    }
    for(int i = digits.size() - 1; i >= 0; i--)//除了最高位，要补齐前导0*********
    {
        if(i == digits.size() - 1)
        {
            printf("%d",digits[i]);
            continue;
        }
        if(digits[i] / 100000000 != 0)
        {
            printf("%d",digits[i]);
            continue;
        }
        int mul = 100000000;
        bool all_zero = 0;
        while(digits[i] / mul == 0)
        {
            //std::cout << "0";
            printf("0");
            if(mul == 1)
            {
                all_zero = 1;
                break;
            }
            mul /= 10;
        }
        if(!all_zero)
        {
          printf("%d",digits[i]);
            //std::cout << digits[i];
        }
    }
    //std::cout << std::endl;
  }

  void int2048::popzero()
  {
    for(int i = digits.size() - 1; i >= 0; i--)
    {
      if(digits[i] == 0)
      {
        digits.pop_back();
      }
      else
      {
        break;
      }
    }
    if(digits.size() == 0)
    {
      digits.push_back(0);
      sign = 1;
    }
  }

  int2048 &int2048::realadd(const sjtu::int2048 &b)
  {
    int carry = 0;
    int len = std::max(digits.size(), b.digits.size());
    digits.resize(len);
    for(int i = 0; i < len; i++)
    {
      int sum = 0;
      if(i >= b.digits.size())
      {
        sum = digits[i] + carry;
        digits[i] = sum % base;
        carry = sum / base;
        continue;
      }
      sum = digits[i] + b.digits[i] + carry;
      digits[i] = sum % base;
      carry = sum / base;
    }
    if(carry)
    {
      digits.push_back(carry);
    }
    return *this;
  }

  int2048 &int2048::realminus(const sjtu::int2048 &b)//已经确保是大-小了
  {
    int carry = 0;
    for(int i = 0; i < digits.size(); i++)
    {
      if(i >= b.digits.size())
      {
        digits[i] = digits[i] - carry;
      }
      else{
        digits[i] = digits[i] - b.digits[i] - carry;
      }
      carry = 0;
      if(digits[i] < 0)
      {
        digits[i] += base;
        carry++;
      }
    }
    popzero();
    return *this;
  }

  int int2048::cmp(const int2048 &b)const//比较绝对值大小（0表示相等）
  {
    if(digits.size() > b.digits.size())
    {
      return 1;
    }
    if(digits.size() < b.digits.size())
    {
      return -1;
    }
    for(int i = digits.size() - 1; i >= 0; i--)
    {
      if(digits[i] > b.digits[i])
      {
        return 1;
      }
      if(digits[i] < b.digits[i])
      {
        return -1;
      }
    }
    return 0;
  }

  int2048 &int2048::add(const int2048 &b)
  {
    if(sign == b.sign)
    {
      realadd(b);
      return *this;
    }
    int cmpmax = cmp(b);
    if(cmpmax >= 0)
    {
      realminus(b);
      return *this;
    }
    int2048 tmp = b;
    tmp.realminus(*this);
    *this = tmp;
    return *this;
  }
  int2048 &int2048::minus(const int2048 &b)
  {
    if(sign != b.sign)
    {
        realadd(b);
        return *this;
    }
    int cmpmax = cmp(b);
    if(cmpmax >= 0)
    {
        realminus(b);
        return *this;
    }
    int2048 tmp = b;
    tmp.realminus(*this);
    tmp.sign = !tmp.sign;
    *this = tmp;
    return *this;
  }

  int2048 add(int2048 A, const int2048 &B)
  {
    return A.add(B);
  }
  int2048 minus(int2048 A, const int2048 &B)
  {
    return A.minus(B);
  }





  int2048 int2048::operator+() const{
    return *this;
  }
  int2048 int2048::operator-() const{
    if(digits.size() == 1 && digits[0] == 0)
    {
        return *this;
    }
    int2048 A;
    A = *this;
    A.sign = A.sign ^ 1;
    return A;
  }
  int2048 &int2048::operator=(const int2048 &b)
  {
    this->sign = b.sign;
    this->digits = b.digits;
    return *this;
  }
  int2048 &int2048::operator+=(const int2048 &b)
  {
    this->add(b);
    return *this;
  }
  int2048 operator+(int2048 A,const int2048 &B)
  {
    A.add(B);
    return A;
  }
  int2048 &int2048::operator-=(const int2048 &b)
  {
    this->minus(b);
    return *this;
  }
  int2048 operator-(int2048 A,const int2048 &B)
  {
    A.minus(B);
    return A;
  }


  void FFT(std::vector<int2048::Complex> &a, bool bo)//a表示当前要处理的数组
  {
    int n = a.size();
    int j = 0;
    for(int i = 1; i < n; i++)
    {
        int bit = n / 2;
        while(j & bit)
        {
            j ^= bit;
            bit /= 2;
        }
        j ^= bit;
        if(i < j)
        {
            std::swap(a[i],a[j]);
        }
    }
    for(int len = 2; len <= n; len *= 2)
    {
        double angle = 2 * PI / len;
        if(bo)
        {
            angle = -angle;
        }
        int2048::Complex trans_w(cos(angle), sin(angle));
        for(int i = 0; i < n; i += len)
        {
            int2048::Complex w(1);
            for(int j = 0; j < len / 2; j++)
            {
                int2048::Complex x = a[i + j];
                int2048::Complex y = a[i + j + len / 2] * w;
                a[i + j] = x + y;
                a[i + j + len / 2] = x - y;
                w *= trans_w;
            }
        }
    }
    if(bo)
    {
        for(int i = 0; i < n; i++)
        {
            a[i] /= n;
        }
    }

    // int n = a.size();
    // if(n == 1)
    // {
    //     return;
    // }
    // std::vector<int2048::Complex> a0,a1;
    // a0.assign(n/2,0);
    // a1.assign(n/2,0);
    // for(int i = 0; i < n / 2; i++)
    // {
    //     a0[i] = a[2 * i];
    //     a1[i] = a[2 * i + 1];
    // }
    // FFT(a0, bo);
    // FFT(a1, bo);
    // //开始合并
    // double angle = 2 * PI /n;
    // if(bo == 1)
    // {
    //     angle = -angle;
    // }
    // int2048::Complex trans_w(cos(angle), sin(angle));
    // int2048::Complex cur_w(1);
    // for(int i = 0; i < n / 2; i++)
    // {
    //     int2048::Complex x = a0[i], y = a1[i] * cur_w;
    //     a[i] = x + y;
    //     a[i + n / 2] = x - y;
    //     cur_w *= trans_w;
    //     // if(bo)
    //     // {
    //     //     cur_w /= trans_w;
    //     // }
    //     // else{
    //     //     cur_w *= trans_w;
    //     // }
    // }
  }
  std::string FFT_multiple(std::string A,std::string B)
  {
    std::vector<int> a,b;
    std::vector<int2048::Complex> root1, root2;
    for(int i = A.size() - 1; i >= 0; i -= 3)
    {
        int st = std::max(0,i - 2);
        int tmp = std::stoi(A.substr(st, i - st + 1));
        a.push_back(tmp);
        root1.push_back(tmp);
    }
    for(int i = B.size() - 1; i >= 0; i -= 3)
    {
        int st = std::max(0,i - 2);
        int tmp = std::stoi(B.substr(st, i - st + 1));
        b.push_back(tmp);
        root2.push_back(tmp);
    }
    int n = 1;
    while(n < a.size() + b.size())
    {
        n *= 2;
    }
    for(int i = root1.size(); i < n; i++)
    {
        root1.push_back(0);
    }
    for(int i = root2.size(); i < n; i++)
    {
        root2.push_back(0);
    }
    FFT(root1,0);
    FFT(root2,0);
    for(int i = 0; i < n; i++)
    {
        root1[i] *= root2[i];
    }
    FFT(root1,1);
    std::vector<int> result(n);
    long long carry = 0;
    for(int i = 0; i < n; i++)
    {
        long long tmp = (long long)(root1[i].real() + 0.5) + carry;//四舍五入
        if(tmp < 0)
        {
            tmp = 0;
        }
        carry = tmp / 1000;
        result[i] = tmp % 1000;
    }
    while(carry)
    {
        result.push_back(carry % 1000);
        carry /= 1000;
    }
    while(result.size() > 1 && result.back() == 0)
    {
        result.pop_back();
    }
    std::string ans;
    ans += std::to_string(result.back());
    for(int i = result.size() - 2; i >= 0; i--)
    {
        std::string s = std::to_string(result[i]);
        while(s.size() < 3)
        {
            s = "0" + s;
        }
        ans += s;
    }
    return ans;
  }

  int2048 &int2048::multiple(const int2048 &b)
  {
    if(this->digits[0] == 0 && this->digits.size() == 1)
    {
        return *this;
    }
    if(b.digits.size() == 1 && b.digits[0] == 0)
    {
        this->sign = 1;
        this->digits.clear();
        this->digits.push_back(0);
        return *this;
    }
    if(this->sign != b.sign)
    {
        this->sign = 0;
    }
    else {
        this->sign = 1;
    }
    if(b.digits.size() == 1)
    {
      long long k = b.digits[0];
      long long carry = 0;
      for(int i = 0; i < digits.size(); i++)
      {
        long long tmp = 1ll * digits[i] * k + carry;//1ll不能乘在后面，会整型截断
        carry = tmp / base;
        //digits[i] = (int) tmp % base;——相当于先对tmp进行类型转换——溢出！
        digits[i] = tmp % base;
      }
      while(carry)
      {
        digits.push_back(carry % base);
        carry /= base;
      }
      popzero();
      return *this;
    }
    if(digits.size() == 1)
    {
      long long k = digits[0];
      long long carry = 0;
      digits.clear();
      for(int i = 0; i < b.digits.size(); i++)
      {
        long long tmp = 1ll * b.digits[i] * k + carry;
        carry = tmp / base;
        tmp = tmp % base;
        digits.push_back(tmp);
      }
      while(carry)
      {
        digits.push_back(carry % base);
        carry /= base;
      }
      popzero();
      return *this;
    }
    if(digits.size() > 1000 && b.digits.size() > 1000)
    {
        std::string str1 = "", str2 = "";
        for(int i = digits.size() - 1; i >= 0; i--)
        {
            std::string tmp = std::to_string(digits[i]);
            if(i != digits.size() - 1)
            {
                while(tmp.size() < 9)
                {
                    tmp = "0" + tmp;
                }
            }
            str1 += tmp;
        }
        for(int i = b.digits.size() - 1; i >= 0; i--)
        {
            std::string tmp = std::to_string(b.digits[i]);
            if(i != b.digits.size() - 1)
            {
                while(tmp.size() < 9)
                {
                    tmp  = "0" + tmp;
                }
            }
            str2 += tmp;
        }
        int tmp_sign = sign;
        std::string result = FFT_multiple(str1, str2);
        read(result);
        sign = tmp_sign;
        popzero();
        return *this;
    }
    //return *this;
    // if(digits.size() > 1000)
    // {

    // }
    std::vector<long long> ans;
    ans.clear();
    for(int i = 0; i < digits.size() + b.digits.size(); i++)
    {
        ans.push_back(0);
    }
    long long carry = 0;
    for(int i = 0; i < b.digits.size(); i++)
    {
        for(int j = 0; j < digits.size(); j++)
        {
            long long cur = ans[i+j] + carry + 1ll * digits[j] * b.digits[i];
            //ans[i+j] += 1ll * digits[j] * b.digits[i];
            ans[i+j] = cur % base;
            carry = cur / base;//为了防止long long 溢出，要改成边累加边进位************
        }
        ans[i + digits.size()] += carry;
        carry = 0;//*******************************bug */
    }
    carry = 0;
    for(int i = 0; i < ans.size(); i++) 
    {
        long long val = ans[i] + carry;
        carry = val / base;
        ans[i] = val % base;
    }
    if (carry) 
    {
        ans.push_back(carry);
        carry = 0;
    }
    digits.clear();
    digits.assign(ans.size(),0);
    for(int i = 0; i < ans.size(); i++)
    {
        digits[i] = ans[i];
    }
    //digits = ans;
    popzero();
    return *this;
  }
  int2048 &int2048::operator*=(const int2048 &b)
  {
    this->multiple(b);
    return *this;
  }
  int2048 operator*(int2048 A,const int2048 &B)
  {
    A.multiple(B);
    return A;
  }
  void realdivide(const int2048 &A,const int2048 &B, int2048 &result, int2048 &left)
  {
    result.digits.clear(); result.sign = 1;
    left.digits.clear(); left.sign = 1;
    left.popzero();
    if(A.cmp(B) < 0)
    {
      result.digits.push_back(0);
      left = A;
      left.sign = 1;
      left.popzero();
      return;
    }
    for(int i = A.digits.size() - 1; i >= (int)(A.digits.size() - B.digits.size()); i--)
    {
      left.digits.insert(left.digits.begin(), A.digits[i]);
    }
    left.popzero();
    for(int i = (int)(A.digits.size() - B.digits.size()); i >= 0; i--)
    {
      if(i < A.digits.size() - B.digits.size())
      {
        left.digits.insert(left.digits.begin(),A.digits[i]);
        left.popzero();
      }
        
        int num = 0;
        int l = 0, r = base - 1;
        int mid = l + (r - l) / 2;
        while(l <= r)
        {
            mid = l + (r - l) / 2;
            int2048 tmp = B;
            tmp.multiple(int2048(mid));
            //最后要找到乘积小于等于left的最大mid
            if(tmp.cmp(left) <= 0)//商为mid的时候，乘积小了/一样
            {
                num = mid;
                l = mid + 1;
            }
            else{
                r = mid - 1;
            }
        }
        int2048 tmp = B;
        tmp.multiple(int2048(num));
        left.realminus(tmp);
        result.digits.push_back(num);
    }
    std::vector<int> tmp_res;
    tmp_res.clear();
    for(int i = result.digits.size() - 1; i >= 0; i--)
    {
        tmp_res.push_back(result.digits[i]);
    }
    result.digits = tmp_res;
    result.popzero();
  }
  int2048 &int2048::operator/=(const int2048 &b)
  {
    if(this->digits.size() == 1 && this->digits[0] == 0)
    {
        return *this;
    }
    bool bo = 0;
    if(sign != b.sign)
    {
        bo = 1;
    }
    int2048 A = *this, B = b;
    A.sign = B.sign = 1;
    int2048 result, left;
    realdivide(A, B, result, left);
    if(bo)
    {
        if(left.digits.size() != 1 || left.digits[0] != 0)
        {
            result.add(int2048(1));
        }
    }
    result.sign = !bo;
    result.popzero();
    *this = result;
    return *this;
  }
  int2048 operator/(int2048 A,const int2048 &B)
  {
    A /= B;
    return A;
  }
  int2048 &int2048::operator%=(const int2048 &b)
  {
    int2048 tmp;
    tmp = *this;
    tmp /= b;
    tmp *= b;
    tmp = *this - tmp;
    *this = tmp;
    return *this;
  }
  int2048 operator%(int2048 A,const int2048 &B)
  {
    A %= B;
    return A;
  }

  std::istream &operator>>(std::istream &is, int2048 &num)
  {
    std::string s;
    is >> s;
    num.read(s);
    return is;
  }
  std::ostream &operator<<(std::ostream &os, const int2048 &num)
  {
    if(!num.sign)
    {
        os << "-";
    }
    for(int i = num.digits.size() - 1; i >= 0; i--)
    {
        if(i == num.digits.size() - 1)
        {
            os << num.digits[i];
            continue;
        }
        if(num.digits[i] / 100000000 != 0)
        {
            os << num.digits[i];
            continue;
        }
        std::string s = "";
        int len = 9;
        for(int j = 100000000; j >= 1; j /= 10)
        {
            if(num.digits[i] / j == 0)
            {
                len--;
            }
            else{
                break;
            }
        }
        for(int j = 1; j <= 9 - len; j++)
        {
            s += '0';
        }
        os << s;
        if(len == 0)
        {
            continue;
        }
        os << num.digits[i];
    }
    return os;
  }
  bool operator==(const int2048 &A, const int2048 &B)
  {
    //int2048 C = A;
    if(A.sign == B.sign && A.cmp(B) == 0)
    {
        return 1;
    }
    return 0;
  }
  bool operator!=(const int2048 &A,const int2048 &B)
  {
    if(A == B)
    {
        return 0;
    }
    return 1;
  }
  bool operator<(const int2048 &A,const int2048 &B)
  {
    if(A.sign == 0 && B.sign == 1)
    {
        return 1;
    }
    if(A.sign == 1 && B.sign == 0)
    {
        return 0;
    }
    //int2048 C = A;
    if(A.sign == 0)
    {
        if(A.cmp(B) == 1)
        {
            return 1;
        }
        return 0;
    }
    if(A.cmp(B) == -1)
    {
        return 1;
    }
    return 0;
  }
  bool operator>(const int2048 &A, const int2048 &B)
  {
    if(A < B)
    {
        return 0;
    }
    if(A == B)
    {
        return 0;
    }
    return 1;
  }
  bool operator<=(const int2048 &A,const int2048 &B)
  {
    if(A > B)
    {
        return 0;
    }
    return 1;
  }
  bool operator>=(const int2048 &A, const int2048 &B)
  {
    if(A < B)
    {
        return 0;
    }
    return 1;
  }
} // namespace sjtu