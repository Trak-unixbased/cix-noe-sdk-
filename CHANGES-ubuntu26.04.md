# cix-noe-sdk – correctifs pour Ubuntu 26.04 LTS / noyau 7.x (Orange Pi 6 Plus)

Cible : Orange Pi 6 Plus, SoC CIX **CD8180** (Sky1, 8 × Cortex-A720 + 4 × Cortex-A520,
NPU ArmChina Zhouyi V3), 32 Go de RAM, Ubuntu 26.04 LTS aarch64, noyau 7.x.

## Ce que contient le dépôt

| Élément | Nature | Traitement |
|---|---|---|
| `cix-npu-driver-dkms` | **sources** du module noyau `aipu` 6.2.0 (GPL-2.0) | corrigé, compilé et vérifié |
| `cix-npu-umd`, `cix-noe-umd`, `cix-ai-engine` | bibliothèques précompilées + roues Python | empaquetage corrigé |
| `cix-llama-cpp`, `cix-ai-test`, `cix-mnn` | binaires précompilés | empaquetage et scripts corrigés |

Les binaires CIX ne sont pas modifiés : seul le code source disponible (driver, scripts,
métadonnées Debian) l'est.

## Vérifications effectuées

* Compilation croisée `aarch64-linux-gnu-gcc 13.3` contre **Linux 7.0** (noyau GA d'Ubuntu
  26.04) et **Linux 7.3**, avec `W=1` : **0 erreur, 0 avertissement**.
* Construction **DKMS réelle** (dkms 3.0.11) depuis le `.deb` produit, modpost complet
  (exports et namespaces `DMA_BUF` vérifiés) pour 7.0 et 7.3.
* Les symboles importés par `aipu.ko` (151 en 7.0, 150 en 7.3) sont tous exportés par les deux noyaux. Les
  structures privées du noyau dont dépend le driver (`iommu_dma_cookie`,
  `scmi_perf_domain`) ont la même disposition en 7.0 et en 7.3.
* `shellcheck` propre sur tous les scripts ; `dash -n` sur les scripts mainteneur.
* Paquets validés avec `dpkg-deb --info/--contents` et `lintian` (voir plus bas pour les
  avertissements restants, qui viennent tous des binaires CIX).

**Pas encore testé sur la carte** : le chargement du module, l'exécution NPU et les
scripts mainteneur réels (apt/dpkg) restent à valider sur l'Orange Pi 6 Plus (procédure
en fin de document).

## Driver noyau `aipu` – correctifs

### Critiques (déclenchables depuis l'espace utilisateur)

| # | Fichier | Problème | Correctif |
|---|---|---|---|
| K1 | `aipu_job_manager.c` | `KILL_TIMEOUT_JOB` avec un id inexistant : `destroy_aipu_job()` sur la **sentinelle** de liste → corruption mémoire noyau | recherche explicite, `-ENOENT` si absent |
| K2 | `aipu_dma_buf.c` | `dma_buf_get/attach/map_attachment` renvoient `ERR_PTR`, testés contre NULL → oops avec un fd invalide | `IS_ERR()` + propagation du code |
| K3 | `aipu_dma_buf.c` | free/get_info acceptaient **n'importe quel** dma-buf (confusion de type sur `->priv`) | contrôle `dmabuf->ops == &aipu_dma_buf_ops` |
| K4 | `aipu_job_manager.c` | `partition_id`/`core_id` (u32) copiés dans des `int` → valeurs négatives acceptées → accès hors bornes | variables `u32`, bornes vérifiées |
| K5 | `aipu_job_manager.c` | `enable_prof=1` → appel de callbacks SoC **NULL** (sky1 n'en fournit pas), en contexte IRQ → panic | tests des pointeurs |
| K6 | `aipu_priv.c`, `aipu_io.c`, `zhouyi.c` | accès registre non aligné (`REQ_IO`) → abort sur mémoire Device ARM64 ; débordement de 1 à 3 octets en fin de région | alignement sur 4 et borne `offset <= size - 4` |
| K7 | `aipu_priv.c` + règle udev | `/dev/aipu` en **0666** : tout utilisateur local écrivait les registres NPU | 0660, groupe `render` + `uaccess` |
| K8 | `aipu_mm.c` | `mmap`/`FREE_BUF` sans contrôle de propriétaire : accès ou libération des buffers NPU d'un autre processus | contrôle même fd / même processus (root autorisé) |
| K9 | `aipu_dma_buf.c` | `DETACH_DMA_BUF` cherchait par numéro de fd seulement → un autre processus pouvait détacher vos imports | recherche par (fd, fichier) |
| K10 | `aipu_job_manager.c` | `QUERY_STATUS` : `max_cnt` non borné → allocations de plusieurs Go | plafond de 1024 statuts (ABI conservée via `poll_cnt`) |
| K11 | `aipu_job_manager.c` | `free_{group,sflag}_id` : débordement u32 sur `first_id + size` | comparaison sans débordement |

### Cycle de vie et robustesse

* `aipu.c` : `armchina_aipu_probe()` renvoyait **0** quand la création des partitions
  échouait. Le pointeur statique `aipu` restait par ailleurs pendant après un échec de probe,
  `-EPROBE_DEFER` ou unbind/bind (use-after-free).
* `aipu.c` : `copy_to_user()` renvoyait un nombre d'octets positif, vu comme un succès
  (`GET_DRIVER_VERSION`, `ALLOC_GRID_ID`, `QUERY_STATUS`). Toutes les erreurs de copie
  renvoient maintenant `-EFAULT`, et `QUERY_STATUS` ne renvoie plus 0 quand la copie
  initiale échoue.
* `aipu.c` : `KILL_TIMEOUT_JOB` lisait 8 octets alors que l'ioctl est déclaré `_IOW(__u32)`.
* `aipu.c` : la référence runtime-PM était perdue quand `open()` échouait ; `.poll` renvoie
  maintenant `__poll_t`.
* `aipu_irq.c` : la workqueue était détruite **avant** `free_irq()`, ce qui créait une fenêtre
  de use-after-free. `partition` est maintenant renseigné avant `request_irq()`, et le
  message des IRQ partagées est limité en fréquence.
* `aipu_job_manager.c` : `SLAB_PANIC` est retiré (un échec de probe faisait paniquer le
  système). Les allocations sont testées, la file d'attente en `ERR_PTR` n'est plus utilisée
  comme pointeur, la fuite de job est corrigée quand la hold-TCB échoue, et le NULL est testé
  avant déréférence dans le bottom-half.
* `zhouyi/v3_priv.c` : les données firmware (DT/ACPI) sont validées : au plus 8 clusters,
  avec des identifiants bornés. La « configuration par défaut » annoncée échouait toujours ;
  elle fonctionne maintenant. Les fichiers sysfs sont nettoyés en cas d'échec.
* `aipu_common.c` : les fuites de référence runtime-PM dans `ext_registers` sont corrigées
  (`echo foo > ext_registers` empêchait la mise en veille du NPU).
* `sky1/sky1.c` :
  * le DVFS est **facultatif** : sans domaine « perf », le NPU tourne à fréquence fixe au lieu
    de ne pas se charger ;
  * use-after-free supprimé dans `devfreq_remove` ;
  * `core_mask` 0/2 renvoie `-ENODEV` au lieu d'un probe « réussi » qui plantait au remove ;
  * côté ACPI, les cœurs introuvables sont gérés ;
  * la table ACPI `CIXH4000` est enregistrée hors `#ifdef CONFIG_OF`.
* `aipu_mm.c` : la réservation IOVA « never-map » vérifie maintenant le type de cookie IOMMU
  (union depuis 6.15). Elle refuse aussi une limite DMA nulle ou non alignée, qui faisait
  boucler le probe environ 2³² fois, et ne passe plus de NULL à `__free_iova`.

### Performance

* `aipu_mm.c` : `dma_wmb()` entre l'écriture de `next` et l'effacement de `GRID_END` dans
  `aipu_mm_link_tcb()`. Sur ARM64, ces deux écritures vers de la mémoire Normal-NC pouvaient
  être réordonnées : le NPU risquait alors de suivre un pointeur périmé quand un job est
  chaîné à un command pool en cours d'exécution.
* `aipu_irq.c` : workqueue ordonnée **WQ_HIGHPRI**. Le bottom-half réveille les threads en
  attente de fin de job, sa latence s'ajoute donc à chaque inférence.
* `aipu_job_manager.c` : l'instrumentation de débogage TCB/IOVA est retirée du chemin de
  soumission quand `V3_IOVA_DEBUG=0`.

### Construction

* `Makefile` : chemins basés sur `$(src)` (plus `$(PWD)`). `EXTRA_CFLAGS` (obsolète) est
  retiré, la cible V3_1 (fichiers inexistants) devient V3_2, et l'appel direct
  `make KDIR=…` fonctionne.
* `dkms.conf` : `CLEAN` utilise le noyau ciblé (et non `uname -r`), et
  `BUILD_EXCLUSIVE_ARCH="^aarch64$"` est ajouté.

## Empaquetage Debian – correctifs

| Problème | Conséquence | Correctif |
|---|---|---|
| `postinst` de `cix-ai-engine` et `cix-noe-umd` : **ligne vide avant le shebang** | dpkg : « Exec format error », paquets jamais configurés | shebang en ligne 1 ; `build-debs.sh` refuse ce cas |
| `/usr/share/cix/lib` absent du chemin du chargeur | `libnoe.so.3` introuvable ; `libnoe` fait `dlopen("libaipudrv.so")` par nom : backend NPU introuvable | `/etc/ld.so.conf.d/*.conf` + déclencheur `ldconfig` |
| `pip install` de libnoe sans `--no-index` | accès à PyPI pendant dpkg (échec hors ligne) | installation hors ligne depuis `/usr/share/cix/pypi` |
| Aucun `prerm` Python | roues laissées dans le Python système après `apt remove` | `prerm` qui désinstalle les roues |
| `prerm` DKMS : `dkms status` renvoie toujours 0 | test inopérant | test de la sortie |
| `postinst` DKMS : `|| true` partout | échec de compilation invisible | `common.postinst` de DKMS + message clair |
| Dépendances incomplètes | `libstdc++6`, `libgomp1` et `libvulkan1` non déclarés ; `cix-ai-test` ne dépendait pas de `cix-noe-umd` | `Depends`/`Recommends` complets |
| Permissions | en-têtes et `.so` en 0755 | normalisés par `build-debs.sh` |
| Versions | — | `X-ubuntu-26.04.1` : se met à jour proprement par-dessus `X-ubuntu-26.04` |

### Scripts

* `install.sh` : en-têtes `linux-headers-$(uname -r)` (et non plus seulement les en-têtes du
  noyau constructeur). Les globs installaient **à la fois** les variantes cixdeb13 et
  ubuntu26.04 ; l'installation se fait maintenant en une seule transaction `apt` depuis
  `dist/`. Le script tourne en root sans sudo et vérifie le résultat DKMS.
* `uninstall.sh` : il ne supprime plus aveuglément `/usr/src/aipu-*` (seulement les dossiers
  orphelins), et utilise le bon nom de roue MNN.
* `llamacpp_*.sh` :
  * masque des cœurs A720 **détecté** (`CPU part 0xd81`) ; sur le CD8180 on retrouve bien
    `0xFE1`, 8 cœurs ;
  * chemins entre guillemets, et `wiki.test.raw` résolu à côté du script ;
  * `llama-server` écoute sur **127.0.0.1** par défaut, avec une **clé d'API obligatoire**
    (fichier 0600). Il écoutait auparavant sur l'IP LAN, sans authentification.

### Authentification HTTP (401/403)

Le seul service HTTP du SDK est `llama-server` (binaire CIX). Il renvoie **401** pour une clé
absente **et** pour une clé invalide. Pour distinguer **401 (absente)** de **403
(invalide/expirée)**, un exemple de reverse-proxy nginx est fourni dans
`/usr/share/doc/cix-ai-test/examples/nginx-llama-auth.conf`. Un jeton statique n'expire pas :
pour gérer l'expiration, passer par `auth_request` avec un validateur JWT.

## Construction et installation

```bash
./build-debs.sh                # paquets dans ./dist (+ SHA256SUMS)
sudo ./install.sh              # en-têtes noyau, DKMS, puis apt install ./dist/*.deb
```

`DEBFULLNAME` / `DEBEMAIL` renseignent le champ `Maintainer` et le changelog.

## Validation sur la carte

```bash
dkms status aipu                       # aipu/6.2.0, <noyau>, aarch64: installed
sudo modprobe aipu && dmesg | grep -i aipu
ls -l /dev/aipu                        # crw-rw----+ root render
ldconfig -p | grep -E 'libnoe|libaipudrv'
python3 -c "import libnoe, NOE_Engine; print('ok')"
/usr/share/cix/bin/noe_benchmark ...   # test NPU (modèles dans /usr/share/cix/testdata)
```

## Limites connues (non corrigées ici)

* **ioctl après unbind** : `filp->private_data` pointe vers une structure devm libérée si le
  device est délié alors que des descripteurs sont ouverts. C'était déjà le cas avant. La
  correction demande un comptage de références (kref) dans le driver.
* **compat 32 bits** : `struct aipu_job_status_query` contient un pointeur. Une UMD armhf ne
  peut pas utiliser `QUERY_STATUS` (le SDK est livré en aarch64 uniquement).
* **Cycle de vie dma-buf exporté** : `FREE_DMA_BUF` libère la mémoire même si un importeur
  détient encore une référence. La correction propre consiste à libérer dans `.release`, ce
  qui change la sémantique côté UMD.
* **lintian** signale encore : binaires dans `/usr/share`, binaires non strippés et non PIE,
  `RPATH` des variantes Vulkan, changelogs constructeur. Tout cela relève de l'organisation
  des binaires CIX ; l'UMD et les scripts CIX supposent `/usr/share/cix`.
