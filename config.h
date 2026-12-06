/* hml configuration: the account table. Edit, then rebuild with `make`.
 * Included by hml.c only; other files see accounts/naccounts through the
 * extern declarations in hml.h. */

#define LEN(a) ((int)(sizeof(a) / sizeof *(a)))

static const Channel gmail[] = {
    {"[Gmail]/All Mail", "All", 1},
    {"[Gmail]/Drafts", "Drafts", 1},
    {"[Gmail]/Sent Mail", "Sent", 1},
    {"[Gmail]/Trash", "Trash", 0},
};

const Account accounts[] = {
    {"cc", "imap.gmail.com", 993, "smtp.gmail.com", 465, "costa@codechem.com",
     "gpg -q --for-your-eyes-only --no-tty -d "
     "~/.password-store/costa@halicea.com.gpg",
     "~/.mail/cc", gmail, LEN(gmail)},
    {"km", "imap.gmail.com", 993, "smtp.gmail.com", 465, "kosta.mihajlov@gmail.com",
     "gpg -q --for-your-eyes-only --no-tty -d ~/.password-store/kosta.mihajlov@gmail.com.gpg", "~/.mail/km", gmail, LEN(gmail)},
    {"chgm", "imap.gmail.com", 993, "smtp.gmail.com", 465, "costa.halicea@gmail.com",
     "gpg -q --for-your-eyes-only --no-tty -d ~/.password-store/costa.halicea@gmail.com.gpg", "~/.mail/chgm", gmail, LEN(gmail)},
};
const int naccounts = LEN(accounts);

/* shell commands run once after `hml recv` (all accounts done; not on
 * status or -n dry runs) and after a successful `hml send`; "" = none */
const char *postrecv = "hml new";
const char *postsend = "hml new"; /* local delivery searchable at once */

/* local delivery: `hml send` puts mail for anyone @localdomain (or
 * @localhost) into the maildir <localbox>/<localpart>/ instead of
 * handing it to SMTP; no account is needed. `hml new` indexes those
 * boxes as <localdomain>/<localpart> (path:hai/main). hai's agents
 * (one Maildir each: the inbox in new/, every session in cur/) and the
 * user's own hai inbox live here; `deleted` on a message here is its T
 * flag, and `hml recv` expunges it. */
const char *localdomain = "hai";
const char *localbox = "~/.mail/hai";

/* search index: <mailroot>/.hml.db, an hml-only cache that `hml new`
 * rebuilds from scratch if deleted. Queries name boxes <account>/<near>,
 * e.g. path:cc/Sent */
const char *mailroot = "~/.mail";

/* tags derived from folders: a message with a file in a listed folder
 * carries that tag; a message in none of them is tag:inbox. Flag tags
 * (unread, flagged, replied, draft, passed) come from the maildir flags. */
const FolderTag foldertags[] = {
    {"Sent", "sent"},
    {"Drafts", "draft"},
    {"Trash", "deleted"},
};
const int nfoldertags = LEN(foldertags);

/* tag rules: `hml new` applies each to the messages it just indexed
 * that match the query. Manual `hml tag` edits (kept in
 * <mailroot>/.htags, replayed on rebuild) always win over rules. */
const TagRule tagrules[] = {
    /* hai's message bus: every agent's conversation is tag:hai and
     * stays out of the inbox (hed's hai plugin is where it is read) */
    {"+hai -inbox", "path:hai/**"},

    /* codechem forms */
    {"+job-application -inbox", "from:mailer@codechem.com subject:\"New Contact Application\""},
    {"+job-application -inbox", "from:mailer@halicea.com subject:\"New Job Application\""},
    {"+contact -inbox", "to:contact@codechem.com"},

    /* notifications / newsletters */
    {"+linkedin -inbox", "from:linkedin.com"},
    {"+linkedin +job-alert -inbox", "from:jobalerts-noreply@linkedin.com"},
    {"+github -inbox", "from:github.com"},
    {"+slack -inbox", "from:slack.com"},
    {"+bills +hetzner -inbox", "from:hetzner.com"},
    {"+quora -inbox", "from:quora.com"},

    /* banking — never inbox, as the notmuch rules had it */
    {"+bank -inbox", "from:unibank.com.mk"},
    {"+bank -inbox", "from:nlb.mk or from:24x7.com.mk"},
    {"+bank -inbox", "from:revolut.com"},
    {"+bank -inbox", "from:paypal.com"},
    {"+bank -inbox", "from:halkbank.mk"},
    {"+bank -inbox", "from:deutsche-bank.de or (from:db.com and not from:chess-db.com)"},
    {"+bank -inbox", "from:stb.com.mk"},
    {"+bank -inbox", "from:kb.com.mk"},
};
const int ntagrules = LEN(tagrules);

/* gateway: the bus reaches the outside through the accounts. Inbound,
 * `hml new` delivers to a route's local address every message it
 * indexes from an account box that matches the route's query, and to
 * the bus address that sent it every reply to something that crossed
 * before (stamped Hai-Intent: answer when that was hai's question).
 * Outbound, `hml send` mails a message for gateway (the user's bus
 * address) on to the outside party it answers, From the account. The
 * crossings live in <mailroot>/.hroutes; never delete it. Whoever
 * matches a route drives an agent, so keep its from: term tight - or,
 * when strangers are the point, route to a sealed agent (hai.conf
 * [agent NAME] prompt/tools/approve). The third field is the From name
 * the outside sees on that agent's mail; NULL = the bus address. */
const Route routes[] = {
    {"to:costa+hai@codechem.com and (from:costa@codechem.com or from:kosta.mihajlov@gmail.com or from:costa.halicea@gmail.com)", "main@hai", NULL},
};
const int nroutes = LEN(routes);
const char *gateway = "user@hai";
