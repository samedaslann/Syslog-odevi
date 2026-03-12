# 🐧 Linux Syslog Okuyucu ve Bağlı Liste Entegrasyonu

Bu proje, İşletim Sistemleri dersi kapsamında geliştirilmiş olup, sistem günlüklerinin (Syslog) bellek üzerinde dinamik olarak yönetilmesini amaçlayan bir C uygulamasıdır. 

Uygulama, okunan log kayıtlarını **Çift Yönlü Bağlı Liste (Doubly Linked List)** veri yapısı kullanarak belleğe alır ve sistem yöneticilerinin ihtiyaç duyduğu şekilde sondan başa doğru (yeniden eskiye) performanslı bir şekilde listeler.

---

## 📌 Projenin Amacı ve Teknik Motivasyon

Syslog mekanizması, Linux sistemlerde hataları (troubleshooting) ve güvenlik olaylarını takip etmek için kullanılır. Sistem logları sürekli akan ve boyutu önceden bilinemeyen veriler olduğu için, statik diziler (array) yerine dinamik olarak büyüyebilen bağlı liste veri yapısı tercih edilmiştir.

### Neden Çift Yönlü Bağlı Liste?
Sistem yöneticileri bir hata analizi yaparken logları genellikle en eskiden değil, **en güncel olaydan geriye doğru** okurlar. Bu projede Çift Yönlü Bağlı Liste kullanılmasının temel sebebi şudur:
* Tek Yönlü Bağlı Liste (Singly Linked List) kullanılsaydı, listenin sonundaki güncel loglara ulaşmak için her seferinde $O(n)$ zaman karmaşıklığıyla baştan sona tarama yapmak gerekecekti.
* Çift Yönlü Bağlı Liste yapısında tutulan `tail` (kuyruk) ve `prev` (önceki) işaretçileri sayesinde, listeye son eklenen loglardan geriye doğru **$O(1)$ karmaşıklığı ile** anında ve performans kaybı yaşanmadan okuma yapılabilmektedir.

---

## 🏗️ Mimari ve Kullanılan Bileşenler

Proje iki temel yapı taşı (struct) üzerine inşa edilmiştir:

1. **`SyslogNode`:** Her bir log kaydını temsil eden düğümdür. İçerisinde log metnini (`logMessage`), kronolojik olarak bir önceki logu gösteren `prevNode` ve bir sonraki logu gösteren `nextNode` işaretçilerini barındırır.
2. **`DoubleLinkedList`:** Listenin başlangıcını (`head`) ve sonunu (`tail`) takip eden kontrol mekanizmasıdır. Yeni düğüm ekleme (`appendLog`) ve tersten okuma (`printLogsReverse`) işlemleri bu yapı üzerinden yönetilir. Ayrıca `freeList` fonksiyonu ile belleğe ayrılan alanlar temizlenerek *memory leak* (bellek sızıntısı) önlenmiştir.

---

## ⚠️ Geliştirme Ortamı ve Simülasyon Notu

Bu proje **Windows** ortamında (Dev-C++ IDE) geliştirilmiştir. Linux tabanlı `/var/log/syslog` dizini Windows dosya sisteminde fiziksel olarak bulunmadığından, uygulamanın dosya okuma (File I/O) işlemleri simüle edilmiştir. 

Mimariyi ve veri yapısını test edebilmek amacıyla kaynak kod ile aynı dizinde **`syslog_ornek.txt`** adında gerçek Linux loglarını barındıran bir dosya oluşturulmuş ve programın bu dosyayı okuması sağlanmıştır. Veri yapısı ve bellek yönetimi mantığı orijinal Syslog yapısına tamamen sadık kalacak şekilde tasarlanmıştır.

---

## 🚀 Kurulum ve Çalıştırma

Proje standart C kütüphaneleri kullanmaktadır ve ekstra bir bağımlılık (dependency) gerektirmez.

1. Repoyu bilgisayarınıza klonlayın:
   ```bash
   git clone [https://github.com/KULLANICI_ADIN/REPO_ADIN.git](https://github.com/KULLANICI_ADIN/REPO_ADIN.git)
