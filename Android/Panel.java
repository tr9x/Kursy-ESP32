package pl.z3r.zwozka;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.print.PrintManager;
import android.util.Base64;
import android.view.WindowManager;
import android.webkit.*;
import android.widget.Toast;
import java.io.*;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

public final class Panel extends Activity {
    private static final String BASE = "http://192.168.4.1";
    private static final int EXPORT = 10, IMPORT = 11;
    private final ExecutorService io = Executors.newSingleThreadExecutor();
    private WebView web, paper;
    private ValueCallback<Uri[]> chooser;
    private String pending;

    private void note(String text) {
        runOnUiThread(() -> Toast.makeText(this, text, Toast.LENGTH_LONG).show());
    }

    private final class Reports {
        @JavascriptInterface public void save(String name, String data) {
            if (data == null || data.length() > 32000000 || name == null ||
                !name.matches("[a-zA-Z0-9_-]{1,120}[.](zip|json|csv|html|txt)")) {
                note("Nieprawidłowa nazwa lub zbyt duży plik.");
                return;
            }
            runOnUiThread(() -> {
                if (pending != null || isDestroyed()) return;
                pending = data;
                String type = name.endsWith(".zip") ? "application/zip" :
                    name.endsWith(".csv") ? "text/csv" :
                    name.endsWith(".html") ? "text/html" : name.endsWith(".txt") ? "text/plain" : "application/json";
                try {
                    startActivityForResult(new Intent(Intent.ACTION_CREATE_DOCUMENT)
                        .addCategory(Intent.CATEGORY_OPENABLE).setType(type)
                        .putExtra(Intent.EXTRA_TITLE, name), EXPORT);
                } catch (RuntimeException e) {
                    pending = null;
                    note("Nie udało się otworzyć wyboru miejsca zapisu.");
                }
            });
        }

        @JavascriptInterface public void printReport(String name, String html) {
            runOnUiThread(() -> {
                if (isDestroyed()) return;
                if (paper != null) paper.destroy();
                paper = new WebView(Panel.this);
                paper.getSettings().setBlockNetworkLoads(true);
                paper.getSettings().setAllowFileAccess(false);
                paper.getSettings().setAllowContentAccess(false);
                paper.setWebViewClient(new WebViewClient() {
                    @Override public void onPageFinished(WebView page, String url) {
                        if (page != paper || isDestroyed()) return;
                        PrintManager manager = getSystemService(PrintManager.class);
                        if (manager != null) manager.print(name, page.createPrintDocumentAdapter(name), null);
                        else note("Brak usługi wydruku.");
                    }
                });
                paper.loadDataWithBaseURL(null, html, "text/html", "UTF-8", null);
            });
        }
    }

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        web = new WebView(this);
        web.setBackgroundColor(0xff0c1219);
        android.widget.FrameLayout frame = new android.widget.FrameLayout(this);
        frame.addView(web);
        frame.setOnApplyWindowInsetsListener((v, insets) -> {
            v.setPadding(insets.getSystemWindowInsetLeft(), insets.getSystemWindowInsetTop(),
                         insets.getSystemWindowInsetRight(), insets.getSystemWindowInsetBottom());
            return insets.consumeSystemWindowInsets();
        });
        setContentView(frame);
        WebSettings settings = web.getSettings();
        settings.setAllowFileAccess(false);
        settings.setAllowContentAccess(false);
        settings.setDomStorageEnabled(true);
        settings.setJavaScriptEnabled(true);
        settings.setMediaPlaybackRequiresUserGesture(false);
        web.setWebViewClient(new WebViewClient() {
            @Override public boolean shouldOverrideUrlLoading(WebView page, WebResourceRequest req) {
                return true;
            }
            @Override public WebResourceResponse shouldInterceptRequest(WebView page, WebResourceRequest req) {
                String url = req.getUrl().toString();
                if (!req.isForMainFrame() && url.equals(BASE+"/api") && req.getMethod().equals("POST")) return null;
                if (req.isForMainFrame() && req.getMethod().equals("GET") &&
                    (url.equals(BASE+"/view") || url.equals(BASE+"/admin"))) {
                    try {
                        return new WebResourceResponse("text/html","UTF-8",getAssets().open("index.html"));
                    } catch (IOException e) { note("Błąd odczytu panelu."); }
                }
                return new WebResourceResponse("text/plain","UTF-8",403,"Forbidden",null,null);
            }
        });
        web.setWebChromeClient(new WebChromeClient() {
            @Override public boolean onShowFileChooser(WebView page, ValueCallback<Uri[]> callback,
                                                       FileChooserParams params) {
                if (chooser != null) chooser.onReceiveValue(null);
                chooser = callback;
                try {
                    startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT)
                        .addCategory(Intent.CATEGORY_OPENABLE).setType("*/*"), IMPORT);
                } catch (RuntimeException e) {
                    chooser = null;
                    callback.onReceiveValue(null);
                }
                return true;
            }
        });
        web.addJavascriptInterface(new Reports(), "Android");
        web.loadUrl(BASE+"/view");
    }

    @Override protected void onActivityResult(int request, int result, Intent intent) {
        super.onActivityResult(request, result, intent);
        Uri uri = result == RESULT_OK && intent != null ? intent.getData() : null;
        if (uri != null && !"content".equals(uri.getScheme())) uri = null;
        if (request == IMPORT && chooser != null) {
            chooser.onReceiveValue(uri == null ? null : new Uri[]{uri});
            chooser = null;
        }
        if (request == EXPORT) {
            String data = pending;
            pending = null;
            if (uri == null) return;
            if (data == null) { note("Ponów zapis raportu."); return; }
            final Uri dest = uri;
            io.execute(() -> {
                try (OutputStream out = getContentResolver().openOutputStream(dest,"wt")) {
                    if (out == null) throw new IOException();
                    out.write(Base64.decode(data,Base64.DEFAULT));
                } catch (IOException | RuntimeException e) { note("Nie udało się zapisać pliku."); return; }
                note("Zapisano plik.");
            });
        }
    }
    @Override protected void onPause() { web.onPause(); super.onPause(); }
    @Override protected void onResume() { super.onResume(); web.onResume(); }
    @Override protected void onDestroy() {
        io.shutdown();
        if (paper != null) paper.destroy();
        web.destroy();
        super.onDestroy();
    }
}
