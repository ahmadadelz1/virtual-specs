# -*- coding: utf-8 -*-
# Generates i18n.h: LANGNAME/LANG_RTL/LANG_FONT + STR[NLANG][NSTR] wide-string tables,
# escaped as \uXXXX so the C++ source stays plain ASCII regardless of compiler locale.

LANGS = ["en","ar_eg","ar_fus","es","fr","de","pt","ru","tr","zh","ja","hi","it","id","ko"]
LANGNAME = {
 "en":"English","ar_eg":"عربي مصري","ar_fus":"عربي فصحى","es":"Español","fr":"Français",
 "de":"Deutsch","pt":"Português","ru":"Русский","tr":"Türkçe","zh":"中文","ja":"日本語",
 "hi":"हिन्दी","it":"Italiano","id":"Bahasa Indonesia","ko":"한국어",
}
RTL = {"ar_eg":True,"ar_fus":True}
FONT = {"zh":"Microsoft YaHei","ja":"Yu Gothic UI","hi":"Nirmala UI","ko":"Malgun Gothic"}

KEYS = ["RAM_LABEL","GPU_LABEL","GPU_CUSTOM","VRAM_LABEL","TOG_ON","TOG_OFF","STATUS_ON","STATUS_OFF",
 "HINT","THEMES","LANGUAGE","CHECKUPD","REQFEAT","CREDIT","WAMSG","WACONFIRM","UNONET","UBAD","ULATEST",
 "UAVAIL","UDLFAIL","UBADHASH","UREADYINSTALL","EHOOK","ESTATE"]

T = {}  # T[key][lang] = text
def add(key, **kw): T[key] = kw

add("RAM_LABEL",
 en="Report installed RAM (GB):", ar_eg="قد الرام اللي يتبعت (جيجا):", ar_fus="سعة الذاكرة العشوائية المُبلّغ عنها (جيجابايت):",
 es="RAM informada (GB):", fr="RAM signalée (Go) :", de="Gemeldeter RAM (GB):", pt="RAM informada (GB):",
 ru="Сообщаемый объём ОЗУ (ГБ):", tr="Bildirilecek RAM (GB):", zh="报告的内存 (GB)：", ja="報告するRAM容量 (GB):",
 hi="रिपोर्ट की जाने वाली RAM (GB):", it="RAM riportata (GB):", id="RAM yang dilaporkan (GB):", ko="보고할 RAM (GB):")

add("GPU_LABEL",
 en="Graphics card to report:", ar_eg="كارت الشاشة اللي يتبعت:", ar_fus="بطاقة الرسومات المُبلَّغ عنها:",
 es="Tarjeta gráfica a informar:", fr="Carte graphique à signaler :", de="Zu meldende Grafikkarte:",
 pt="Placa gráfica a informar:", ru="Видеокарта для отображения:", tr="Bildirilecek ekran kartı:",
 zh="要报告的显卡：", ja="報告するGPU:", hi="रिपोर्ट करने के लिए ग्राफ़िक्स कार्ड:", it="Scheda grafica da segnalare:",
 id="Kartu grafis yang dilaporkan:", ko="보고할 그래픽 카드:")

add("GPU_CUSTOM",
 en="Custom (name unchanged)", ar_eg="تخصيص (الاسم زي ما هو)", ar_fus="مخصص (الاسم دون تغيير)",
 es="Personalizado (nombre sin cambios)", fr="Personnalisé (nom inchangé)", de="Benutzerdefiniert (Name unverändert)",
 pt="Personalizado (nome inalterado)", ru="Свой вариант (имя без изменений)", tr="Özel (ad değişmez)",
 zh="自定义（名称不变）", ja="カスタム（名前は変更しない）", hi="कस्टम (नाम अपरिवर्तित)", it="Personalizzato (nome invariato)",
 id="Kustom (nama tidak berubah)", ko="사용자 지정 (이름 유지)")

add("VRAM_LABEL",
 en="Report GPU memory (GB):", ar_eg="قد فيديو ميموري اللي يتبعت (جيجا):", ar_fus="سعة ذاكرة الرسومات المُبلّغ عنها (جيجابايت):",
 es="Memoria de GPU informada (GB):", fr="Mémoire GPU signalée (Go) :", de="Gemeldeter GPU-Speicher (GB):",
 pt="Memória de GPU informada (GB):", ru="Сообщаемая видеопамять (ГБ):", tr="Bildirilecek GPU belleği (GB):",
 zh="报告的显存 (GB)：", ja="報告するVRAM容量 (GB):", hi="रिपोर्ट की जाने वाली GPU मेमोरी (GB):",
 it="Memoria GPU riportata (GB):", id="Memori GPU yang dilaporkan (GB):", ko="보고할 GPU 메모리 (GB):")

add("TOG_ON",
 en="Turn ON", ar_eg="شغّاله", ar_fus="تشغيل", es="Activar", fr="Activer", de="Einschalten", pt="Ativar",
 ru="Включить", tr="Aç", zh="开启", ja="オンにする", hi="चालू करें", it="Attiva", id="Nyalakan", ko="켜기")

add("TOG_OFF",
 en="Turn OFF", ar_eg="قافله", ar_fus="إيقاف", es="Desactivar", fr="Désactiver", de="Ausschalten", pt="Desativar",
 ru="Выключить", tr="Kapat", zh="关闭", ja="オフにする", hi="बंद करें", it="Disattiva", id="Matikan", ko="끄기")

add("STATUS_ON",
 en="Status: ON - reporting fake specs (apps asked: %ld times)",
 ar_eg="الحالة: شغّاله - بتبعت مواصفات وهمية (الطلبات: %ld)",
 ar_fus="الحالة: قيد التشغيل - يتم الإبلاغ عن مواصفات وهمية (عدد الطلبات: %ld)",
 es="Estado: ACTIVADO - informando specs falsas (consultas: %ld)",
 fr="État : ACTIVÉ - caractéristiques falsifiées (demandes : %ld)",
 de="Status: EIN - meldet falsche Werte (Abfragen: %ld)",
 pt="Status: ATIVADO - informando specs falsas (consultas: %ld)",
 ru="Статус: ВКЛ — передаются поддельные характеристики (запросов: %ld)",
 tr="Durum: AÇIK - sahte değerler bildiriliyor (istek: %ld)",
 zh="状态：开启 - 正在报告虚假规格（已询问 %ld 次）",
 ja="状態: オン - 偽の仕様を報告中 (問い合わせ回数: %ld)",
 hi="स्थिति: चालू - नकली स्पेक्स रिपोर्ट हो रही हैं (पूछताछ: %ld)",
 it="Stato: ATTIVO - specifiche false in uso (richieste: %ld)",
 id="Status: AKTIF - melaporkan spesifikasi palsu (diminta: %ld kali)",
 ko="상태: 켜짐 - 가짜 사양 보고 중 (요청 횟수: %ld)")

add("STATUS_OFF",
 en="Status: OFF - apps see the real specs", ar_eg="الحالة: مطفّي - البرامج شايفة المواصفات الحقيقية",
 ar_fus="الحالة: متوقف - التطبيقات ترى المواصفات الحقيقية", es="Estado: DESACTIVADO - las apps ven las specs reales",
 fr="État : DÉSACTIVÉ - les applis voient les vraies caractéristiques", de="Status: AUS - Apps sehen die echten Werte",
 pt="Status: DESATIVADO - os apps veem as specs reais", ru="Статус: ВЫКЛ — приложения видят реальные характеристики",
 tr="Durum: KAPALI - uygulamalar gerçek değerleri görüyor", zh="状态：关闭 - 应用看到真实规格",
 ja="状態: オフ - アプリには実際の仕様が見えます", hi="स्थिति: बंद - ऐप्स असली स्पेक्स देखते हैं",
 it="Stato: DISATTIVO - le app vedono le specifiche reali", id="Status: NONAKTIF - aplikasi melihat spesifikasi asli",
 ko="상태: 꺼짐 - 앱이 실제 사양을 봅니다")

add("HINT",
 en="Only raises the numbers apps read. Real memory is unchanged.",
 ar_eg="بس بيغيّر الأرقام اللي البرامج بتقراها. الذاكرة الحقيقية زي ما هي.",
 ar_fus="يرفع فقط الأرقام التي تقرؤها التطبيقات. الذاكرة الفعلية لا تتغيّر.",
 es="Solo sube los números que leen las apps. La memoria real no cambia.",
 fr="Modifie seulement les valeurs lues par les applis. La mémoire réelle reste inchangée.",
 de="Ändert nur die von Apps gelesenen Werte. Der echte Speicher bleibt unverändert.",
 pt="Só altera os números lidos pelos apps. A memória real não muda.",
 ru="Изменяет только значения, которые видят приложения. Реальная память не меняется.",
 tr="Yalnızca uygulamaların okuduğu sayıları yükseltir. Gerçek bellek değişmez.",
 zh="只提高应用读取到的数值，真实内存不变。",
 ja="アプリが読み取る数値だけを変更します。実際のメモリは変わりません。",
 hi="केवल ऐप्स द्वारा पढ़े गए आँकड़े बढ़ाता है। असली मेमोरी नहीं बदलती।",
 it="Modifica solo i numeri letti dalle app. La memoria reale resta invariata.",
 id="Hanya menaikkan angka yang dibaca aplikasi. Memori asli tidak berubah.",
 ko="앱이 읽는 수치만 올립니다. 실제 메모리는 변하지 않습니다.")

add("THEMES", en="Themes", ar_eg="الثيمات", ar_fus="السمات", es="Temas", fr="Thèmes", de="Designs",
 pt="Temas", ru="Темы", tr="Temalar", zh="主题", ja="テーマ", hi="थीम", it="Temi", id="Tema", ko="테마")

add("LANGUAGE", en="Language", ar_eg="اللغة", ar_fus="اللغة", es="Idioma", fr="Langue", de="Sprache",
 pt="Idioma", ru="Язык", tr="Dil", zh="语言", ja="言語", hi="भाषा", it="Lingua", id="Bahasa", ko="언어")

add("CHECKUPD",
 en="Check for updates", ar_eg="دوّر على تحديثات", ar_fus="التحقق من وجود تحديثات", es="Buscar actualizaciones",
 fr="Rechercher des mises à jour", de="Nach Updates suchen", pt="Procurar atualizações",
 ru="Проверить обновления", tr="Güncellemeleri denetle", zh="检查更新", ja="更新を確認",
 hi="अपडेट के लिए जाँचें", it="Controlla aggiornamenti", id="Periksa pembaruan", ko="업데이트 확인")

add("REQFEAT",
 en="Request feature or assistance", ar_eg="اطلب ميزة أو مساعدة", ar_fus="طلب ميزة أو مساعدة",
 es="Solicitar función o ayuda", fr="Demander une fonctionnalité ou de l'aide", de="Funktion oder Hilfe anfragen",
 pt="Pedir recurso ou ajuda", ru="Запросить функцию или помощь", tr="Özellik veya yardım iste",
 zh="请求功能或协助", ja="機能リクエスト・サポート依頼", hi="फ़ीचर या सहायता का अनुरोध करें",
 it="Richiedi una funzione o assistenza", id="Minta fitur atau bantuan", ko="기능 요청 또는 지원 요청")

add("CREDIT",
 en="Developed by Dr Ahmad Adel", ar_eg="تطوير د. أحمد عادل", ar_fus="من تطوير د. أحمد عادل",
 es="Desarrollado por el Dr. Ahmad Adel", fr="Développé par le Dr Ahmad Adel", de="Entwickelt von Dr. Ahmad Adel",
 pt="Desenvolvido pelo Dr. Ahmad Adel", ru="Разработано доктором Ахмадом Аделем", tr="Dr. Ahmad Adel tarafından geliştirildi",
 zh="由 Ahmad Adel 博士开发", ja="Dr. Ahmad Adel 開発", hi="डॉ. अहमद आदेल द्वारा विकसित",
 it="Sviluppato dal Dr. Ahmad Adel", id="Dikembangkan oleh Dr. Ahmad Adel", ko="Dr. Ahmad Adel 개발")

add("WAMSG",
 en="Hello, I need assistance with Virtual Specs", ar_eg="أهلاً، محتاج مساعدة في Virtual Specs",
 ar_fus="مرحباً، أحتاج إلى مساعدة بخصوص Virtual Specs", es="Hola, necesito ayuda con Virtual Specs",
 fr="Bonjour, j'ai besoin d'aide avec Virtual Specs", de="Hallo, ich brauche Hilfe mit Virtual Specs",
 pt="Olá, preciso de ajuda com o Virtual Specs", ru="Здравствуйте, мне нужна помощь с Virtual Specs",
 tr="Merhaba, Virtual Specs ile ilgili yardıma ihtiyacım var", zh="你好，我需要有关 Virtual Specs 的帮助",
 ja="こんにちは、Virtual Specsについて助けが必要です", hi="नमस्ते, मुझे Virtual Specs में सहायता चाहिए",
 it="Ciao, ho bisogno di aiuto con Virtual Specs", id="Halo, saya butuh bantuan dengan Virtual Specs",
 ko="안녕하세요, Virtual Specs 관련 도움이 필요합니다")

add("WACONFIRM",
 en="Open WhatsApp to message the developer?", ar_eg="تفتح واتساب تبعت للمطوّر؟", ar_fus="فتح واتساب لمراسلة المطوّر؟",
 es="¿Abrir WhatsApp para escribir al desarrollador?", fr="Ouvrir WhatsApp pour contacter le développeur ?",
 de="WhatsApp öffnen, um den Entwickler zu kontaktieren?", pt="Abrir o WhatsApp para falar com o desenvolvedor?",
 ru="Открыть WhatsApp, чтобы написать разработчику?", tr="Geliştiriciyle yazışmak için WhatsApp açılsın mı?",
 zh="要打开 WhatsApp 联系开发者吗？", ja="開発者にメッセージを送るためWhatsAppを開きますか？",
 hi="डेवलपर को संदेश भेजने के लिए WhatsApp खोलें?", it="Aprire WhatsApp per scrivere allo sviluppatore?",
 id="Buka WhatsApp untuk menghubungi pengembang?", ko="개발자에게 메시지를 보내려면 WhatsApp을 여시겠습니까?")

add("UNONET",
 en="Could not reach the update server.", ar_eg="معرفناش نوصل لسيرفر التحديثات.", ar_fus="تعذّر الوصول إلى خادم التحديثات.",
 es="No se pudo contactar al servidor de actualizaciones.", fr="Impossible de joindre le serveur de mises à jour.",
 de="Update-Server nicht erreichbar.", pt="Não foi possível contatar o servidor de atualizações.",
 ru="Не удалось связаться с сервером обновлений.", tr="Güncelleme sunucusuna ulaşılamadı.",
 zh="无法连接到更新服务器。", ja="更新サーバーに接続できませんでした。", hi="अपडेट सर्वर तक नहीं पहुँच सका।",
 it="Impossibile contattare il server di aggiornamento.", id="Tidak dapat menghubungi server pembaruan.",
 ko="업데이트 서버에 연결할 수 없습니다.")

add("UBAD",
 en="The update information was unreadable.", ar_eg="بيانات التحديث مش مفهومة.", ar_fus="تعذّرت قراءة معلومات التحديث.",
 es="La información de actualización no se pudo leer.", fr="Les informations de mise à jour sont illisibles.",
 de="Die Update-Informationen konnten nicht gelesen werden.", pt="As informações de atualização não puderam ser lidas.",
 ru="Не удалось прочитать сведения об обновлении.", tr="Güncelleme bilgisi okunamadı.",
 zh="更新信息无法读取。", ja="更新情報を読み取れませんでした。", hi="अपडेट जानकारी पढ़ी नहीं जा सकी।",
 it="Le informazioni di aggiornamento non sono leggibili.", id="Informasi pembaruan tidak dapat dibaca.",
 ko="업데이트 정보를 읽을 수 없습니다.")

add("ULATEST",
 en="You already have the latest version.", ar_eg="عندك آخر نسخة أصلاً.", ar_fus="لديك بالفعل أحدث إصدار.",
 es="Ya tienes la última versión.", fr="Vous avez déjà la dernière version.", de="Sie haben bereits die neueste Version.",
 pt="Você já tem a versão mais recente.", ru="У вас уже установлена последняя версия.",
 tr="Zaten en son sürüme sahipsiniz.", zh="您已经是最新版本。", ja="すでに最新バージョンです。",
 hi="आपके पास पहले से नवीनतम संस्करण है।", it="Hai già l'ultima versione.", id="Anda sudah memiliki versi terbaru.",
 ko="이미 최신 버전을 사용 중입니다.")

add("UAVAIL",
 en="A newer version (%s) is available.\nDownload and install it now?",
 ar_eg="فيه نسخة أحدث (%s).\nتحمّلها وتترّكبها دلوقتي؟",
 ar_fus="يتوفّر إصدار أحدث (%s).\nهل تريد تنزيله وتثبيته الآن؟",
 es="Hay una versión más reciente (%s).\n¿Descargarla e instalarla ahora?",
 fr="Une nouvelle version (%s) est disponible.\nLa télécharger et l'installer maintenant ?",
 de="Eine neuere Version (%s) ist verfügbar.\nJetzt herunterladen und installieren?",
 pt="Uma versão mais nova (%s) está disponível.\nBaixar e instalar agora?",
 ru="Доступна новая версия (%s).\nЗагрузить и установить сейчас?",
 tr="Daha yeni bir sürüm (%s) mevcut.\nŞimdi indirilip kurulsun mu?",
 zh="有新版本 (%s) 可用。\n现在下载并安装吗？",
 ja="新しいバージョン (%s) があります。\n今すぐダウンロードしてインストールしますか？",
 hi="एक नया संस्करण (%s) उपलब्ध है।\nक्या अभी डाउनलोड और इंस्टॉल करें?",
 it="È disponibile una versione più recente (%s).\nScaricarla e installarla ora?",
 id="Versi baru (%s) tersedia.\nUnduh dan pasang sekarang?",
 ko="최신 버전 (%s)이 있습니다.\n지금 다운로드하여 설치하시겠습니까?")

add("UDLFAIL",
 en="Download failed.", ar_eg="التحميل فشل.", ar_fus="فشل التنزيل.", es="Error al descargar.",
 fr="Échec du téléchargement.", de="Download fehlgeschlagen.", pt="Falha no download.",
 ru="Загрузка не удалась.", tr="İndirme başarısız oldu.", zh="下载失败。", ja="ダウンロードに失敗しました。",
 hi="डाउनलोड विफल हुआ।", it="Download non riuscito.", id="Unduhan gagal.", ko="다운로드에 실패했습니다.")

add("UBADHASH",
 en="The downloaded file failed its security check and was discarded.",
 ar_eg="الملف اللي اتحمّل فشل في فحص الأمان واتحذف.", ar_fus="فشل الملف الذي تم تنزيله في فحص الأمان وتم حذفه.",
 es="El archivo descargado no superó la verificación de seguridad y fue descartado.",
 fr="Le fichier téléchargé a échoué au contrôle de sécurité et a été supprimé.",
 de="Die heruntergeladene Datei hat die Sicherheitsprüfung nicht bestanden und wurde verworfen.",
 pt="O arquivo baixado falhou na verificação de segurança e foi descartado.",
 ru="Загруженный файл не прошёл проверку безопасности и был удалён.",
 tr="İndirilen dosya güvenlik denetiminden geçemedi ve silindi.",
 zh="下载的文件未通过安全检查，已被丢弃。",
 ja="ダウンロードしたファイルはセキュリティチェックに失敗したため破棄されました。",
 hi="डाउनलोड की गई फ़ाइल सुरक्षा जाँच में विफल रही और हटा दी गई।",
 it="Il file scaricato non ha superato il controllo di sicurezza ed è stato eliminato.",
 id="File yang diunduh gagal pemeriksaan keamanan dan telah dihapus.",
 ko="다운로드한 파일이 보안 검사에 실패하여 삭제되었습니다.")

add("UREADYINSTALL",
 en="A new version (%s) was downloaded and verified.\nInstall it now?",
 ar_eg="فيه نسخة جديدة (%s) اتحمّلت واتتأكّدنا منها.\nتترّكب دلوقتي؟",
 ar_fus="تم تنزيل إصدار جديد (%s) والتحقق منه.\nهل تريد تثبيته الآن؟",
 es="Se descargó y verificó una nueva versión (%s).\n¿Instalarla ahora?",
 fr="Une nouvelle version (%s) a été téléchargée et vérifiée.\nL'installer maintenant ?",
 de="Eine neue Version (%s) wurde heruntergeladen und geprüft.\nJetzt installieren?",
 pt="Uma nova versão (%s) foi baixada e verificada.\nInstalar agora?",
 ru="Новая версия (%s) загружена и проверена.\nУстановить сейчас?",
 tr="Yeni bir sürüm (%s) indirildi ve doğrulandı.\nŞimdi kurulsun mu?",
 zh="新版本 (%s) 已下载并通过验证。\n现在安装吗？",
 ja="新しいバージョン (%s) がダウンロードされ検証されました。\n今すぐインストールしますか？",
 hi="एक नया संस्करण (%s) डाउनलोड और सत्यापित हो चुका है।\nक्या अभी इंस्टॉल करें?",
 it="Una nuova versione (%s) è stata scaricata e verificata.\nInstallarla ora?",
 id="Versi baru (%s) telah diunduh dan diverifikasi.\nPasang sekarang?",
 ko="새 버전 (%s)이 다운로드되어 확인되었습니다.\n지금 설치하시겠습니까?")

add("EHOOK",
 en="Could not install the hook. Try running as administrator.",
 ar_eg="معرفناش نركّب الـ hook. جرّب تشغّل البرنامج كـ Administrator.",
 ar_fus="تعذّر تثبيت الخطّاف. حاول التشغيل كمسؤول.",
 es="No se pudo instalar el hook. Ejecútalo como administrador.",
 fr="Impossible d'installer le hook. Lancez en tant qu'administrateur.",
 de="Hook konnte nicht installiert werden. Als Administrator ausführen.",
 pt="Não foi possível instalar o hook. Execute como administrador.",
 ru="Не удалось установить перехват. Запустите от имени администратора.",
 tr="Hook kurulamadı. Yönetici olarak çalıştırmayı deneyin.",
 zh="无法安装钩子。请尝试以管理员身份运行。", ja="フックをインストールできませんでした。管理者として実行してください。",
 hi="हुक इंस्टॉल नहीं हो सका। एडमिनिस्ट्रेटर के रूप में चलाएँ।",
 it="Impossibile installare l'hook. Esegui come amministratore.",
 id="Tidak dapat memasang hook. Jalankan sebagai administrator.",
 ko="후크를 설치할 수 없습니다. 관리자 권한으로 실행해 보세요.")

add("ESTATE",
 en="Could not create shared state.", ar_eg="معرفناش نعمل shared state.", ar_fus="تعذّر إنشاء الحالة المشتركة.",
 es="No se pudo crear el estado compartido.", fr="Impossible de créer l'état partagé.",
 de="Freigegebener Zustand konnte nicht erstellt werden.", pt="Não foi possível criar o estado compartilhado.",
 ru="Не удалось создать общее состояние.", tr="Paylaşılan durum oluşturulamadı.",
 zh="无法创建共享状态。", ja="共有状態を作成できませんでした。", hi="साझा स्थिति नहीं बनाई जा सकी।",
 it="Impossibile creare lo stato condiviso.", id="Tidak dapat membuat status bersama.", ko="공유 상태를 만들 수 없습니다.")

def esc(s):
    out = []
    for ch in s:
        o = ord(ch)
        if o < 128 and ch not in ('"','\\','\n'):
            out.append(ch)
        elif ch == '"': out.append('\\"')
        elif ch == '\\': out.append('\\\\')
        elif ch == '\n': out.append('\\n')
        else: out.append('\\u%04X' % o)
    return ''.join(out)

lines = []
lines.append('// AUTO-GENERATED by gen_i18n.py - do not edit by hand.')
lines.append('#pragma once')
lines.append('enum { ' + ', '.join('S_%s'%k for k in KEYS) + ', NSTR };')
lines.append('#define NLANG %d' % len(LANGS))
lines.append('static const wchar_t *LANGNAME[NLANG] = {')
for l in LANGS: lines.append('  L"%s",' % esc(LANGNAME[l]))
lines.append('};')
lines.append('static const bool LANG_RTL[NLANG] = { ' + ', '.join('true' if RTL.get(l) else 'false' for l in LANGS) + ' };')
lines.append('static const wchar_t *LANG_FONT[NLANG] = { ' + ', '.join(('L"%s"'%FONT[l]) if l in FONT else '0' for l in LANGS) + ' };')
lines.append('static const wchar_t *STR[NLANG][NSTR] = {')
for l in LANGS:
    lines.append('{ // %s' % l)
    for k in KEYS:
        lines.append('  L"%s",' % esc(T[k][l]))
    lines.append('},')
lines.append('};')
open('i18n.h','w',encoding='utf-8').write('\n'.join(lines)+'\n')
print("wrote i18n.h:", len(lines), "lines,", len(LANGS), "langs,", len(KEYS), "keys")
