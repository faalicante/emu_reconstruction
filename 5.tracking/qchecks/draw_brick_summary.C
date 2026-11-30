void draw_brick_summary( TString brick_id )
{
  TString fileName = Form("merged_summary_%s.root", brick_id.Data());
  TFile *f = TFile::Open(fileName);
  if (!f || f->IsZombie()) {
    Error("draw_brick_summary", "Could not open file: %s", fileName.Data());
    return;
  }

  TCanvas *c = new TCanvas("t",Form("check tracks in %s", gSystem->WorkingDirectory()),1300,1100);
  gStyle->SetNumberContours(256);
  gStyle->SetPalette(107);
  gStyle->SetOptStat("");
  gStyle->SetPadRightMargin(0.14);

  TH2F *htrtxty = (TH2F*)f->Get("htrtxty");
  TH2F *hxy     = (TH2F*)f->Get("hxy");
  TH2F *hxynpl  = (TH2F*)f->Get("hxynpl");
  TH2F *hxyeff  = (TH2F*)f->Get("hxyeff");

  c->Divide(2,2);

  c->cd(1)->SetLogz();
  htrtxty->Draw("colz");

  c->cd(2);
  hxy->Draw("colz");
  hxy->GetZaxis()->SetRangeUser(0, 4000);

  c->cd(3);
  hxynpl->Draw("colz");
  hxynpl->GetZaxis()->SetRangeUser(30, 60);

  c->cd(4);
  hxyeff->Draw("colz");
  hxyeff->GetZaxis()->SetRangeUser(0.5, 1);

  c->Modified();
  c->Update();
  c->cd(0);
  TDatime time;
  TText *t = new TText();
  t->SetTextSize(0.015);
  t->DrawText(0.25,0.0001, Form("%s/%s    %s",gSystem->WorkingDirectory(), fileName.Data(), time.AsString()) );

  c->SaveAs(Form("track_summary_%s.root",brick_id.Data()));
  c->SaveAs(Form("track_summary_%s.png",brick_id.Data()));
}
